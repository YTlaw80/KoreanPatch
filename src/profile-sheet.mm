#import <AppKit/AppKit.h>

// Korean Text API opens this AppKit sheet outside Cocos. Observe only while
// Multi Profile's name editor is open. Leave the editable text field alone.
static NSView* findCaption(NSView* view,NSString* value) {
    if([view isKindOfClass:NSTextField.class]) {
        NSTextField* field=(NSTextField*)view;
        if(!field.editable && [field.stringValue isEqualToString:value]) return field;
    } else if([view isKindOfClass:NSButton.class] && [((NSButton*)view).title isEqualToString:value]) return view;
    for(NSView* child in view.subviews) {
        if(auto match=findCaption(child,value)) return match;
    }
    return nil;
}

void* observeProfileSheet() {
    auto center=NSNotificationCenter.defaultCenter;
    id observer=[center addObserverForName:NSWindowDidBecomeKeyNotification object:nil
        queue:NSOperationQueue.mainQueue usingBlock:^(NSNotification* note) {
        NSWindow* sheet=note.object;
        if(!sheet.sheetParent) return;
        auto view=sheet.contentView;
        auto title=(NSTextField*)findCaption(view,@"Multi Profiles");
        auto hint=(NSTextField*)findCaption(view,@"Profile name (1-20 characters)");
        if(!title || !hint) return;
        title.stringValue=@"멀티 프로필";
        hint.stringValue=@"프로필 이름 (1~20자)";
        [(NSButton*)findCaption(view,@"OK") setTitle:@"확인"];
        [(NSButton*)findCaption(view,@"Cancel") setTitle:@"취소"];
    }];
    return (__bridge_retained void*)observer;
}

void removeProfileSheetObserver(void* token) {
    if(token) [NSNotificationCenter.defaultCenter removeObserver:(__bridge_transfer id)token];
}
