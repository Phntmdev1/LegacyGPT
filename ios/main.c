/*
 * LegacyGPT Native iOS Launcher (MIT License)
 * Author: @Phntm_dev1 (https://t.me/Phntm_dev1)
 *
 * Pure-C Objective-C Runtime UIWebView wrapper targeting iOS 5.0 - 15.x+
 * Supports both 32-bit armv7 (iPhone 3GS/4/4S/5, iPad 1/2/3/4/mini 1)
 * and 64-bit arm64 (iPhone 5s+, iPad Air+).
 */
typedef unsigned long size_t;
#define NULL ((void *)0)

typedef void *id;
typedef void *SEL;
typedef void *Class;
typedef signed char BOOL;
#define YES ((BOOL)1)
#define NO  ((BOOL)0)

#if defined(__LP64__)
typedef double CGFloat;
typedef long NSInteger;
typedef unsigned long NSUInteger;
#define ENC_INT  "q"
#define ENC_UINT "Q"
#else
typedef float CGFloat;
typedef int NSInteger;
typedef unsigned int NSUInteger;
#define ENC_INT  "i"
#define ENC_UINT "I"
#endif

typedef struct { CGFloat x; CGFloat y; } CGPoint;
typedef struct { CGFloat width; CGFloat height; } CGSize;
typedef struct { CGPoint origin; CGSize size; } CGRect;

/* Objective-C runtime, libc & UIKit entry points */
extern Class objc_getClass(const char *name);
extern SEL   sel_registerName(const char *str);
extern id    objc_msgSend(id self, SEL op, ...);
#if !defined(__LP64__)
extern void  objc_msgSend_stret(void *stretAddr, id self, SEL op, ...);
extern void  exit(int status);
#endif
extern Class objc_allocateClassPair(Class superclass, const char *name, size_t extraBytes);
extern BOOL  class_addMethod(Class cls, SEL name, void *imp, const char *types);
extern void  objc_registerClassPair(Class cls);
extern int   UIApplicationMain(int argc, char *argv[], id principalClassName, id delegateClassName);

static id msg0(id o, const char *s) {
    return ((id (*)(id, SEL))objc_msgSend)(o, sel_registerName(s));
}
static id msg1(id o, const char *s, id a) {
    return ((id (*)(id, SEL, id))objc_msgSend)(o, sel_registerName(s), a);
}
static id msg2(id o, const char *s, id a, id b) {
    return ((id (*)(id, SEL, id, id))objc_msgSend)(o, sel_registerName(s), a, b);
}
static BOOL msg_bool_sel(id o, const char *s, SEL arg) {
    return ((BOOL (*)(id, SEL, SEL))objc_msgSend)(o, sel_registerName(s), arg);
}
static CGRect msg_rect(id o, const char *s) {
#if defined(__LP64__)
    return ((CGRect (*)(id, SEL))objc_msgSend)(o, sel_registerName(s));
#else
    CGRect r;
    ((void (*)(CGRect *, id, SEL))objc_msgSend_stret)(&r, o, sel_registerName(s));
    return r;
#endif
}
static CGRect msg_convert_rect(id o, const char *s, CGRect rect, id ref) {
#if defined(__LP64__)
    return ((CGRect (*)(id, SEL, CGRect, id))objc_msgSend)(o, sel_registerName(s), rect, ref);
#else
    CGRect r;
    ((void (*)(CGRect *, id, SEL, CGRect, id))objc_msgSend_stret)(&r, o, sel_registerName(s), rect, ref);
    return r;
#endif
}
static void msg_set_rect(id o, const char *s, CGRect rect) {
    ((void (*)(id, SEL, CGRect))objc_msgSend)(o, sel_registerName(s), rect);
}
static id nsstr(const char *utf8) {
    Class NSString = objc_getClass("NSString");
    return ((id (*)(id, SEL, const char *))objc_msgSend)(
        (id)NSString, sel_registerName("stringWithUTF8String:"), utf8);
}

static id g_window = NULL;
static id g_rootVC = NULL;
static id g_webView = NULL;
static CGFloat g_topInset = (CGFloat)0.0;

static void apply_webview_height(CGFloat bottomY) {
    if (!g_rootVC || !g_webView) return;
    id rootView = msg0(g_rootVC, "view");
    if (!rootView) return;
    CGRect vb = msg_rect(rootView, "bounds");
    CGFloat maxH = vb.size.height - g_topInset;
    CGFloat h = (bottomY > (CGFloat)0.0) ? (bottomY - g_topInset) : maxH;
    if (h < (CGFloat)120.0) h = (CGFloat)120.0;
    if (h > maxH) h = maxH;
    CGRect f;
    f.origin.x = (CGFloat)0.0;
    f.origin.y = g_topInset;
    f.size.width = vb.size.width;
    f.size.height = h;
    msg_set_rect(g_webView, "setFrame:", f);
}

/* ===== LGPTViewController methods ===== */
static NSUInteger vc_supportedOrientations(id self, SEL _cmd) {
    (void)self; (void)_cmd;
    return 30; /* UIInterfaceOrientationMaskAll */
}
static BOOL vc_shouldAutorotate(id self, SEL _cmd) {
    (void)self; (void)_cmd;
    return YES;
}
static BOOL vc_shouldAutorotateLegacy(id self, SEL _cmd, NSInteger orientation) {
    (void)self; (void)_cmd; (void)orientation;
    return YES;
}
static NSInteger vc_preferredStatusBarStyle(id self, SEL _cmd) {
    (void)self; (void)_cmd;
    return 1; /* UIStatusBarStyleLightContent */
}
static void vc_kbWillShow(id self, SEL _cmd, id note) {
    (void)self; (void)_cmd;
    if (!note || !g_window || !g_rootVC || !g_webView) return;
    id info = msg0(note, "userInfo");
    if (!info) return;
    id val = msg1(info, "objectForKey:", nsstr("UIKeyboardFrameEndUserInfoKey"));
    if (!val) return;
    CGRect kbScreen = msg_rect(val, "CGRectValue");
    CGRect kbWin = msg_convert_rect(g_window, "convertRect:fromWindow:", kbScreen, NULL);
    id rootView = msg0(g_rootVC, "view");
    CGRect kbView = msg_convert_rect(rootView, "convertRect:fromView:", kbWin, NULL);
    if (kbView.origin.y > (CGFloat)100.0) {
        apply_webview_height(kbView.origin.y);
    }
}
static void vc_kbWillHide(id self, SEL _cmd, id note) {
    (void)self; (void)_cmd; (void)note;
    apply_webview_height((CGFloat)0.0);
}
static BOOL vc_shouldStartLoad(id self, SEL _cmd, id webView, id request, NSInteger navType) {
    (void)self; (void)_cmd; (void)webView;
    /* UIWebViewNavigationTypeLinkClicked == 0 */
    if (navType == 0 && request) {
        id url = msg0(request, "URL");
        if (url) {
            id scheme = msg0(url, "scheme");
            if (scheme) {
                BOOL isHttp  = ((BOOL (*)(id, SEL, id))objc_msgSend)(scheme, sel_registerName("isEqualToString:"), nsstr("http"));
                BOOL isHttps = ((BOOL (*)(id, SEL, id))objc_msgSend)(scheme, sel_registerName("isEqualToString:"), nsstr("https"));
                if (isHttp || isHttps) {
                    id app = msg0((id)objc_getClass("UIApplication"), "sharedApplication");
                    ((BOOL (*)(id, SEL, id))objc_msgSend)(app, sel_registerName("openURL:"), url);
                    return NO;
                }
            }
        }
    }
    return YES;
}

/* ===== LGPTAppDelegate methods ===== */
static id app_window(id self, SEL _cmd) {
    (void)self; (void)_cmd;
    return g_window;
}
static void app_setWindow(id self, SEL _cmd, id win) {
    (void)self; (void)_cmd;
    g_window = win;
}

static void configure_web_defaults(void) {
    id defaults = msg0((id)objc_getClass("NSUserDefaults"), "standardUserDefaults");
    if (defaults) {
        ((void (*)(id, SEL, BOOL, id))objc_msgSend)(
            defaults, sel_registerName("setBool:forKey:"), NO, nsstr("WebKitWebSecurityEnabled"));
        msg0(defaults, "synchronize");
    }
}

static BOOL app_didFinishLaunching(id self, SEL _cmd, id application, id launchOptions) {
    (void)self; (void)_cmd; (void)application; (void)launchOptions;

    configure_web_defaults();

    /* Dark #171717 background color */
    id darkColor = ((id (*)(id, SEL, CGFloat, CGFloat, CGFloat, CGFloat))objc_msgSend)(
        (id)objc_getClass("UIColor"),
        sel_registerName("colorWithRed:green:blue:alpha:"),
        (CGFloat)0.09, (CGFloat)0.09, (CGFloat)0.09, (CGFloat)1.0);

    /* Main screen bounds */
    id screen = msg0((id)objc_getClass("UIScreen"), "mainScreen");
    CGRect bounds = msg_rect(screen, "bounds");

    /* Window */
    id winAlloc = msg0((id)objc_getClass("UIWindow"), "alloc");
    g_window = ((id (*)(id, SEL, CGRect))objc_msgSend)(winAlloc, sel_registerName("initWithFrame:"), bounds);
    msg1(g_window, "setBackgroundColor:", darkColor);

    /* Root View Controller */
    g_rootVC = msg0(msg0((id)objc_getClass("LGPTViewController"), "alloc"), "init");
    id rootView = msg0(g_rootVC, "view");
    msg1(rootView, "setBackgroundColor:", darkColor);

    /* Compute UIWebView frame (20pt inset under status bar on iOS 7+) */
    CGRect vBounds = msg_rect(rootView, "bounds");
    BOOL isIOS7Plus = msg_bool_sel(g_rootVC, "respondsToSelector:", sel_registerName("topLayoutGuide"));
    g_topInset = (isIOS7Plus && vBounds.size.height > (CGFloat)40.0) ? (CGFloat)20.0 : (CGFloat)0.0;
    vBounds.origin.y += g_topInset;
    vBounds.size.height -= g_topInset;

    /* UIWebView */
    id wvAlloc = msg0((id)objc_getClass("UIWebView"), "alloc");
    g_webView = ((id (*)(id, SEL, CGRect))objc_msgSend)(wvAlloc, sel_registerName("initWithFrame:"), vBounds);
    ((void (*)(id, SEL, NSUInteger))objc_msgSend)(g_webView, sel_registerName("setAutoresizingMask:"), 18); /* Flex W | H */
    ((void (*)(id, SEL, BOOL))objc_msgSend)(g_webView, sel_registerName("setOpaque:"), NO);
    msg1(g_webView, "setBackgroundColor:", darkColor);
    msg1(g_webView, "setDelegate:", g_rootVC);

    /* Disable rubber-band scroll bounce on outer webview */
    if (msg_bool_sel(g_webView, "respondsToSelector:", sel_registerName("scrollView"))) {
        id sv = msg0(g_webView, "scrollView");
        if (sv) {
            ((void (*)(id, SEL, BOOL))objc_msgSend)(sv, sel_registerName("setBounces:"), NO);
        }
    }

    /* Observe keyboard show/hide so chat bar stays above keyboard */
    id nc = msg0((id)objc_getClass("NSNotificationCenter"), "defaultCenter");
    if (nc) {
        ((void (*)(id, SEL, id, SEL, id, id))objc_msgSend)(
            nc, sel_registerName("addObserver:selector:name:object:"),
            g_rootVC, sel_registerName("kbWillShow:"), nsstr("UIKeyboardWillShowNotification"), NULL);
        ((void (*)(id, SEL, id, SEL, id, id))objc_msgSend)(
            nc, sel_registerName("addObserver:selector:name:object:"),
            g_rootVC, sel_registerName("kbWillHide:"), nsstr("UIKeyboardWillHideNotification"), NULL);
    }

    /* Load bundled index.html */
    id bundle = msg0((id)objc_getClass("NSBundle"), "mainBundle");
    id indexUrl = msg2(bundle, "URLForResource:withExtension:", nsstr("index"), nsstr("html"));
    if (indexUrl) {
        id req = msg1((id)objc_getClass("NSURLRequest"), "requestWithURL:", indexUrl);
        msg1(g_webView, "loadRequest:", req);
    }

    msg1(rootView, "addSubview:", g_webView);
    msg1(g_window, "setRootViewController:", g_rootVC);
    msg0(g_window, "makeKeyAndVisible");

    return YES;
}

static void register_classes(void) {
    Class vcCls = objc_allocateClassPair(objc_getClass("UIViewController"), "LGPTViewController", 0);
    if (vcCls) {
        class_addMethod(vcCls, sel_registerName("supportedInterfaceOrientations"), (void *)vc_supportedOrientations, ENC_UINT "@:");
        class_addMethod(vcCls, sel_registerName("shouldAutorotate"), (void *)vc_shouldAutorotate, "c@:");
        class_addMethod(vcCls, sel_registerName("shouldAutorotateToInterfaceOrientation:"), (void *)vc_shouldAutorotateLegacy, "c@:" ENC_INT);
        class_addMethod(vcCls, sel_registerName("preferredStatusBarStyle"), (void *)vc_preferredStatusBarStyle, ENC_INT "@:");
        class_addMethod(vcCls, sel_registerName("kbWillShow:"), (void *)vc_kbWillShow, "v@:@");
        class_addMethod(vcCls, sel_registerName("kbWillHide:"), (void *)vc_kbWillHide, "v@:@");
        class_addMethod(vcCls, sel_registerName("webView:shouldStartLoadWithRequest:navigationType:"), (void *)vc_shouldStartLoad, "c@:@@" ENC_INT);
        objc_registerClassPair(vcCls);
    }

    Class appCls = objc_allocateClassPair(objc_getClass("UIResponder"), "LGPTAppDelegate", 0);
    if (appCls) {
        class_addMethod(appCls, sel_registerName("window"), (void *)app_window, "@@:");
        class_addMethod(appCls, sel_registerName("setWindow:"), (void *)app_setWindow, "v@:@");
        class_addMethod(appCls, sel_registerName("application:didFinishLaunchingWithOptions:"), (void *)app_didFinishLaunching, "c@:@@");
        objc_registerClassPair(appCls);
    }
}

int main(int argc, char *argv[]) {
    id pool = msg0(msg0((id)objc_getClass("NSAutoreleasePool"), "alloc"), "init");
    configure_web_defaults();
    register_classes();
    int ret = UIApplicationMain(argc, argv, NULL, nsstr("LGPTAppDelegate"));
    if (pool) msg0(pool, "drain");
    return ret;
}

#if !defined(__LP64__)
/* Minimal ARMv7 crt1 entry point for iOS 5.0+ LC_UNIXTHREAD compatibility */
__asm__(
    ".text\n"
    ".globl _lgpt_start\n"
    ".align 2\n"
    ".code 32\n"
    "_lgpt_start:\n"
    "  ldr r0, [sp]\n"
    "  add r1, sp, #4\n"
    "  bic sp, sp, #7\n"
    "  bl _main\n"
    "  bl _exit\n"
);
#endif
