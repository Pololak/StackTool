#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>
#include <Geode/ui/Popup.hpp>
#include <Geode/ui/TextInput.hpp>

using namespace geode::prelude;

class StackToolPopup : public geode::Popup {
protected:
    // Copies
    geode::TextInput* m_copiesInput = nullptr;
    int m_copies = 1;

    // Position
    geode::TextInput* m_xPosInput = nullptr;
    float m_xPos = 0.f;
    geode::TextInput* m_yPosInput = nullptr;
    float m_yPos = 0.f;

    // Rotation
    geode::TextInput* m_rotInput = nullptr;
    float m_rot = 0.f;
    // X/Y
    geode::TextInput* m_rotXInput = nullptr;
    float m_rotX = 0.f;
    geode::TextInput* m_rotYInput = nullptr;
    float m_rotY = 0.f;

    // Z Order
    geode::TextInput* m_zOrderInput = nullptr;
    int m_zOrder = 0;

    // Scale
    geode::TextInput* m_scaleInput = nullptr;
    float m_scale = 0.f;
    // X/Y
    geode::TextInput* m_scaleXInput = nullptr;
    float m_scaleX = 0.f;
    geode::TextInput* m_scaleYInput = nullptr;
    float m_scaleY = 0.f;

    bool init() {
        if (!Popup::init(350.f, 250.f)) return false;
        this->m_noElasticity = true;

        auto director = CCDirector::sharedDirector();
        auto winSize = director->getWinSize();

        this->setTitle("Stack Tool", "goldFont.fnt", .8f, 15.f);

        auto xLabel = CCLabelBMFont::create("X", "bigFont.fnt");
        xLabel->setColor(ccc3(0, 225, 255));
        xLabel->setScale(.4f);
        auto yLabel = CCLabelBMFont::create("Y", "bigFont.fnt");
        yLabel->setColor(ccc3(255, 50, 50));
        yLabel->setScale(.4f);

        // Copies

        auto copiesLabel = CCLabelBMFont::create("Copies", "goldFont.fnt");
        copiesLabel->setScale(.65f);
        copiesLabel->setPosition(175.f, 215.f);
        m_mainLayer->addChild(copiesLabel);

        m_copiesInput = geode::TextInput::create(60.f, "C");
        m_copiesInput->setString(CCString::createWithFormat("%d", m_copies)->getCString());
        m_copiesInput->setPosition(175.f, 190.f);
        m_copiesInput->setMaxCharCount(6);
        m_copiesInput->setFilter("0123456789");
        m_copiesInput->setCallback([this](std::string const& num) {
            if (auto value = numFromString<int>(num)) {
                m_copies = value.unwrap();
            }
        });
        m_mainLayer->addChild(m_copiesInput);

        // Pos

        auto positionLabel = CCLabelBMFont::create("Position", "goldFont.fnt");
        positionLabel->setScale(.65f);
        positionLabel->setPosition(87.5f, 165.f);
        m_mainLayer->addChild(positionLabel);

        m_xPosInput = geode::TextInput::create(60.f, "X");
        m_xPosInput->setString(CCString::createWithFormat("%.2f", m_xPos)->getCString());
        m_xPosInput->setPosition(52.5f, 140.f);
        m_xPosInput->setMaxCharCount(9);
        m_xPosInput->setFilter("0123456789.-");
        m_xPosInput->setCallback([this](std::string const& num) {
            if (auto value = numFromString<float>(num)) {
                m_xPos = value.unwrap();
            }
        });
        xLabel->setPositionY(30.f);
        m_xPosInput->addChild(xLabel);
        m_mainLayer->addChild(m_xPosInput);

        m_yPosInput = geode::TextInput::create(60.f, "Y");
        m_yPosInput->setString(CCString::createWithFormat("%.2f", m_yPos)->getCString());
        m_yPosInput->setPosition(122.5f, 140.f);
        m_yPosInput->setMaxCharCount(9);
        m_yPosInput->setFilter("0123456789.-");
        m_yPosInput->setCallback([this](std::string const& num) {
            if (auto value = numFromString<float>(num)) {
                m_yPos = value.unwrap();
            }
        });
        yLabel->setPositionY(30.f);
        m_yPosInput->addChild(yLabel);
        m_mainLayer->addChild(m_yPosInput);

        // Rot

        auto rotationLabel = CCLabelBMFont::create("Rotation", "goldFont.fnt");
        rotationLabel->setScale(.65f);
        rotationLabel->setPosition(87.5f, 115.f);
        m_mainLayer->addChild(rotationLabel);

        m_rotInput = geode::TextInput::create(60.f, "Rot");
        m_rotInput->setString(CCString::createWithFormat("%.2f", m_rot)->getCString());
        m_rotInput->setPosition(87.5f, 90.f);
        m_rotInput->setMaxCharCount(9);
        m_rotInput->setFilter("0123456789.-");
        m_rotInput->setCallback([this](std::string const& num) {
            if (auto value = numFromString<float>(num)) {
                m_rot = value.unwrap();
            }
        });
        m_mainLayer->addChild(m_rotInput);

        m_rotXInput = geode::TextInput::create(60.f, "X");
        m_rotXInput->setString(CCString::createWithFormat("%.2f", m_rotX)->getCString());
        m_rotXInput->setPosition(52.5f, 55.f);
        m_rotXInput->setMaxCharCount(9);
        m_rotXInput->setFilter("0123456789.-");
        m_rotXInput->setCallback([this](std::string const& num) {
            if (auto value = numFromString<float>(num)) {
                m_rotX = value.unwrap();
            }
        });
        xLabel->setPositionY(30.f);
        m_rotXInput->addChild(xLabel);
        m_mainLayer->addChild(m_rotXInput);

        m_rotYInput = geode::TextInput::create(60.f, "Y");
        m_rotYInput->setString(CCString::createWithFormat("%.2f", m_rotY)->getCString());
        m_rotYInput->setPosition(122.5f, 55.f);
        m_rotYInput->setMaxCharCount(9);
        m_rotYInput->setFilter("0123456789.-");
        m_rotYInput->setCallback([this](std::string const& num) {
            if (auto value = numFromString<float>(num)) {
                m_rotY = value.unwrap();
            }
        });
        yLabel->setPositionY(30.f);
        m_rotYInput->addChild(yLabel);
        m_mainLayer->addChild(m_rotYInput);

        // Z Order

        auto zOrderLabel = CCLabelBMFont::create("Z Order", "goldFont.fnt");
        zOrderLabel->setScale(.65f);
        zOrderLabel->setPosition(262.5f, 165.f);
        m_mainLayer->addChild(zOrderLabel);

        m_zOrderInput = geode::TextInput::create(60.f, "Z");
        m_zOrderInput->setString(CCString::createWithFormat("%d", m_zOrder)->getCString());
        m_zOrderInput->setPosition(262.5f, 140.f);
        m_zOrderInput->setMaxCharCount(4);
        m_zOrderInput->setFilter("0123456789-");
        m_zOrderInput->setCallback([this](std::string const& num) {
            if (auto value = numFromString<int>(num)) {
                m_zOrder = value.unwrap();
            }
        });
        m_mainLayer->addChild(m_zOrderInput);

        // Scale

        auto scaleLabel = CCLabelBMFont::create("Scale", "goldFont.fnt");
        scaleLabel->setScale(.65f);
        scaleLabel->setPosition(262.5f, 115.f);
        m_mainLayer->addChild(scaleLabel);

        m_scaleInput = geode::TextInput::create(60.f, "S");
        m_scaleInput->setString(CCString::createWithFormat("%.2f", m_scale)->getCString());
        m_scaleInput->setPosition(262.5f, 90.f);
        m_scaleInput->setMaxCharCount(9);
        m_scaleInput->setFilter("0123456789.-");
        m_scaleInput->setCallback([this](std::string const& num) {
            if (auto value = numFromString<float>(num)) {
                m_scale = value.unwrap();
            }
        });
        m_mainLayer->addChild(m_scaleInput);

        m_scaleXInput = geode::TextInput::create(60.f, "X");
        m_scaleXInput->setString(CCString::createWithFormat("%.2f", m_scaleX)->getCString());
        m_scaleXInput->setPosition(227.5f, 55.f);
        m_scaleXInput->setMaxCharCount(9);
        m_scaleXInput->setFilter("0123456789.-");
        m_scaleXInput->setCallback([this](std::string const& num) {
            if (auto value = numFromString<float>(num)) {
                m_scaleX = value.unwrap();
            }
        });
        xLabel->setPositionY(30.f);
        m_scaleXInput->addChild(xLabel);
        m_mainLayer->addChild(m_scaleXInput);

        m_scaleYInput = geode::TextInput::create(60.f, "Y");
        m_scaleYInput->setString(CCString::createWithFormat("%.2f", m_scaleY)->getCString());
        m_scaleYInput->setPosition(297.5f, 55.f);
        m_scaleYInput->setMaxCharCount(9);
        m_scaleYInput->setFilter("0123456789.-");
        m_scaleYInput->setCallback([this](std::string const& num) {
            if (auto value = numFromString<float>(num)) {
                m_scaleY = value.unwrap();
            }
        });
        yLabel->setPositionY(30.f);
        m_scaleYInput->addChild(yLabel);
        m_mainLayer->addChild(m_scaleYInput);

        auto onStackSpr = ButtonSprite::create("Stack", "goldFont.fnt", "GJ_button_01.png");
        onStackSpr->setScale(.85f);
        auto onStack = CCMenuItemSpriteExtra::create(onStackSpr, this, menu_selector(StackToolPopup::onStack));
        onStack->setPosition(175.f, 22.5f);
        m_buttonMenu->addChild(onStack);

        return true;
    }

    void onStack(CCObject*) {
        auto editorLayer = GameManager::sharedState()->getEditorLayer();
        auto editorUI = editorLayer->m_editorUI;

        log::debug("m_rot {} m_rotX {} m_rotY {}", m_rot, m_rotX, m_rotY);

        if (editorUI->getSelectedObjects()) {
            editorLayer->m_undoObjects->addObject(UndoObject::createWithArray(editorUI->getSelectedObjects(), UndoCommand::Select));
            CCArray* objs = CCArray::create();

            for (int i = 1; i <= m_copies; ++i) {
                editorUI->onDuplicate(nullptr);
                auto selected = editorUI->getSelectedObjects();

                for (auto obj : CCArrayExt<GameObject*>(selected)) {
                    editorUI->moveObject(obj, ccp(m_xPos, m_yPos));

                    if ((m_rot || m_rotX || m_rotY) && obj->canRotateFree()) {
                        float rotX = obj->getRotationX();
                        float rotY = obj->getRotationY();

                        obj->setRotationX(rotX + m_rotX + m_rot);
                        obj->setRotationY(rotY + m_rotY + m_rot);
                    }

                    if (m_scale || m_scaleX || m_scaleY) {
                        float scaleX = obj->m_scaleX;
                        float scaleY = obj->m_scaleY;

                        obj->setScaleX(scaleX + m_scaleX + m_scale);
                        obj->setScaleY(scaleY + m_scaleY + m_scale);
                        obj->m_scaleX = scaleX + m_scaleX + m_scale;
						obj->m_scaleY = scaleY + m_scaleY + m_scale;
                    }

                    if (m_zOrder) {
                        obj->m_zOrder += m_zOrder;
                        if (obj->m_zOrder == 0) {
                            if (m_zOrder > 0)
                                obj->m_zOrder++;
                            else
                                obj->m_zOrder--;
                        }
                    }
                }

                if (editorLayer->m_undoObjects->count() > 0)
                    editorLayer->m_undoObjects->removeLastObject();

                objs->addObjectsFromArray(selected);
            }

            editorLayer->m_undoObjects->addObject(UndoObject::createWithArray(objs, UndoCommand::Paste));
            editorUI->selectObjects(objs, true);
        }

        this->keyBackClicked();
    }

public:
    static StackToolPopup* create() {
        StackToolPopup* ret = new StackToolPopup();
        if (ret && ret->init()) {
            ret->autorelease();
            return ret;
        }
        CC_SAFE_DELETE(ret);
        return nullptr;
    }
};

class $modify(PolzEditorUI, EditorUI) {
    void onStackTool(CCObject*) {
        if (this->getSelectedObjects()->count()) {
            StackToolPopup::create()->show();
        }
        else {
            FLAlertLayer::create("Stack Tool", "No objects selected.", "OK")->show();
        }
    }

    void createMoveMenu() {
        EditorUI::createMoveMenu();

        this->m_editButtonBar->m_buttonArray->addObject(this->getSpriteButton("edit_stackToolBtn_001.png"_spr, menu_selector(PolzEditorUI::onStackTool), nullptr, .9f));
        m_editButtonBar->reloadItems(GameManager::sharedState()->getIntGameVariable("0049"), GameManager::sharedState()->getIntGameVariable("0050"));
    }
};