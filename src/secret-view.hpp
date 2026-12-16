#pragma once

namespace secretView {
using namespace geode::prelude;
using View=std::string_view;

void bind(CCLabelBMFont* label) {
    if(!label || label->getIsBatched() || typeinfo_cast<CCTextInputNode*>(label->getParent())) return;
    vsui::Binding::bind(label,ko::SecretRoom);
}

// Only inspect a vault's own UI when the room opens. Never translate the
// entered code, even if it is identical to a translated name or caption.
void controls(CCNode* node,unsigned depth=0) {
    if(!node || depth>7 || (depth && node->getID().view().find('/')!=View::npos)) return;
    if(typeinfo_cast<CCTextInputNode*>(node) || typeinfo_cast<geode::TextInput*>(node)) return;
    if(auto label=typeinfo_cast<CCLabelBMFont*>(node)) {
        auto raw=label->getString();
        if(raw && !ko::secret::translate(raw).empty()) bind(label);
        return;
    }
    if(auto font=typeinfo_cast<MultilineBitmapFont*>(node)) {
        TranslatedBlock::attach(font,ko::SecretRoom);
        return;
    }
    if(auto children=node->getChildren())
        for(auto child:CCArrayExt<CCNode*>(children)) controls(child,depth+1);
}

void entered(CCNode* node) {
    auto type=View(typeid(*node).name());
    if(type.find("Secret")==View::npos && type.find("MultilineBitmapFont")==View::npos) return;
    auto kind=geode::cocos::getObjectName(node);
    if(kind=="MultilineBitmapFont") {
        // The Wraith replaces its TextArea contents on successive taps.
        auto area=node->getParent();
        auto owner=area ? area->getParent() : nullptr;
        if(owner && geode::cocos::getObjectName(owner)=="SecretLayer5" &&
           typeinfo_cast<TextArea*>(area) && enabled("menus") && korean_text::get())
            TranslatedBlock::attach(static_cast<MultilineBitmapFont*>(node),ko::SecretRoom);
        return;
    }
    if(!ko::secret::room(kind) || !enabled("menus") || !korean_text::get()) return;
    // The same label is reused for every guess. Bind it even when it starts
    // empty so later hints, successes and failures are resolved on change.
    if(kind=="SecretLayer") bind(static_cast<SecretLayer*>(node)->m_messageLabel);
    else if(kind=="SecretLayer2") bind(static_cast<SecretLayer2*>(node)->m_messageLabel);
    else if(kind=="SecretLayer4") bind(static_cast<SecretLayer4*>(node)->m_messageLabel);
    else if(kind=="SecretLayer5") bind(static_cast<SecretLayer5*>(node)->m_messageLabel);
    controls(node);
}
}

// Entrance and dungeon conversations also appear outside the room scene.
// Match a complete authored line, never an arbitrary short dialog button.
class $modify(KoreanSecretDialog,DialogLayer) {
    void displayDialogObject(DialogObject* object) {
        DialogLayer::displayDialogObject(object);
        if(!object || !m_textArea || !m_textArea->m_label || !enabled("menus") || !korean_text::get()) return;
        auto text=ko::secret::translate(object->m_text);
        if(text.empty() || (object->m_text.size()<12 && ko::secret::translate(object->m_character).empty())) return;
        if(TranslatedBlock::attach(m_textArea->m_label,ko::SecretRoom,std::move(text)))
            secretView::bind(m_characterLabel);
    }
};
