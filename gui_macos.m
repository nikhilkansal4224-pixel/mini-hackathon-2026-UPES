#import <Cocoa/Cocoa.h>
#import <WebKit/WebKit.h>

@interface AppDelegate : NSObject <NSApplicationDelegate, NSWindowDelegate>
@property (strong, nonatomic) NSWindow *window;
@property (strong, nonatomic) WKWebView *webView;
@end

@implementation AppDelegate

- (void)applicationDidFinishLaunching:(NSNotification *)aNotification {
    // 1. Create native styled window
    NSRect frame = NSMakeRect(120, 100, 1180, 780);
    self.window = [[NSWindow alloc] initWithContentRect:frame
                                             styleMask:(NSWindowStyleMaskTitled |
                                                        NSWindowStyleMaskClosable |
                                                        NSWindowStyleMaskMiniaturizable |
                                                        NSWindowStyleMaskResizable)
                                               backing:NSBackingStoreBuffered
                                                 defer:NO];
    [self.window setTitle:@"Campus Canteen POS - UPES 2026"];
    [self.window setMinSize:NSMakeSize(850, 600)];
    [self.window center];
    [self.window setDelegate:self];

    // 2. Configure WKWebView to allow local file access
    WKWebViewConfiguration *config = [[WKWebViewConfiguration alloc] init];
    WKPreferences *prefs = [[WKPreferences alloc] init];
    [prefs setValue:@YES forKey:@"allowFileAccessFromFileURLs"];
    [config setPreferences:prefs];

    self.webView = [[WKWebView alloc] initWithFrame:[[self.window contentView] bounds] configuration:config];
    [self.webView setAutoresizingMask:(NSViewWidthSizable | NSViewHeightSizable)];
    [[self.window contentView] addSubview:self.webView];

    // 3. Locate and load index.html from Resources bundle or local path
    NSURL *htmlURL = [[NSBundle mainBundle] URLForResource:@"index" withExtension:@"html"];
    if (!htmlURL) {
        // Fallback to local development directory
        NSString *localPath = [NSString stringWithFormat:@"%@/public/index.html", [[NSFileManager defaultManager] currentDirectoryPath]];
        htmlURL = [NSURL fileURLWithPath:localPath];
    }

    if (htmlURL && [[NSFileManager defaultManager] fileExistsAtPath:[htmlURL path]]) {
        [self.webView loadFileURL:htmlURL allowingReadAccessToURL:[htmlURL URLByDeletingLastPathComponent]];
    } else {
        [self.webView loadHTMLString:@"<html><body style='font-family:sans-serif;padding:40px;text-align:center;'><h2>Campus Canteen POS</h2><p>Could not locate public/index.html</p></body></html>" baseURL:nil];
    }

    // 4. Setup Native Menu Bar
    NSMenu *menubar = [[NSMenu alloc] init];
    NSMenuItem *appMenuItem = [[NSMenuItem alloc] init];
    [menubar addItem:appMenuItem];
    [NSApp setMainMenu:menubar];

    NSMenu *appMenu = [[NSMenu alloc] init];
    NSString *appName = @"Campus Canteen";
    [appMenu addItemWithTitle:[@"Quit " stringByAppendingString:appName] action:@selector(terminate:) keyEquivalent:@"q"];
    [appMenuItem setSubmenu:appMenu];

    // 5. Present Window & Bring to Front
    [self.window makeKeyAndOrderFront:nil];
    [NSApp activateIgnoringOtherApps:YES];
}

- (BOOL)applicationShouldTerminateAfterLastWindowClosed:(NSApplication *)sender {
    return YES;
}

@end

int main(int argc, const char * argv[]) {
    @autoreleasepool {
        [NSApplication sharedApplication];
        [NSApp setActivationPolicy:NSApplicationActivationPolicyRegular];

        AppDelegate *delegate = [[AppDelegate alloc] init];
        [NSApp setDelegate:delegate];

        [NSApp run];
    }
    return 0;
}
