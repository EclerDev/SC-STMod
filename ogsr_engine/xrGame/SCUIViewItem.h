#pragma once
#include "stdafx.h"
#include "ui/UIDialogWnd.h"
#include "ui/UIStatic.h"
#include "Container.h"
#include <sstream>
#include <iomanip>
#include <xrstring.h>
#include "SC_UI.h"
#include "SCUIViewItem.h"
#include "string_table.h"
#include "Actor.h"
#include "inventory_item.h"
#include "Artifact.h"
#include "ui/UIScrollBar.h"
#include "ui/UIScrollView.h"
#include "physic_item.h"
#include "InventoryBox.h"
#include "inventory_item_object.h"

template <typename T>
shared_str ValueToString(const T& value)
{
    std::ostringstream stream;

    if constexpr (std::is_floating_point_v<T>)
        stream << std::setprecision(6) << std::defaultfloat;

    stream << value;

    return shared_str(stream.str().c_str());
}


// Большой фрейм с полной информацией об предмете и его характектеристиках
class CUIItemContainerInfo : public CUIDialogWnd
{
private:
    typedef CUIDialogWnd inherited;

public:
    CUIItemContainerInfo();
    virtual ~CUIItemContainerInfo();

    virtual void Init();

    void SetCommonInfo(CSCItemContainer* item);
    void ClearCommonInfo();

    void SetContainerInfo(CSCItemContainer* item);
    void ClearContainerInfo();

    void SetInfectionInfo(CSCItemContainer* item);
    void ClearInfectionInfo();

    void SetFinalCharInfo(CSCItemContainer* item);
    void ClearFinalCharInfo();

    // virtual void SendMessage(CUIWindow* pWnd, u16 msg, void* pData) {};
    // virtual bool OnMouse(float x, float y, EUIMessages mouse_action) {};
    // virtual bool Onkeyboard(int dik, EUIMessages keyboard_action) {};

    // virtual void Update() override {};
    virtual void Draw() override;

    virtual void Show(CSCItemContainer* item);
    virtual void Hide() override;

protected:
    // #+# Пока инитим чисто в тупую статики
    CUIStatic UI_back;
    CUIStatic UI_item_name;

    CUIScrollView* m_stats_scroll = nullptr;
    CUIStatic m_stats_scroll_back;

    CUIItemInfoMainGroup UI_main_group;
    // CUIItemInfoCommonGroup* UI_common_info_group = nullptr;

    CUIWindow UI_small_char_info;


    CActor* owner = nullptr;

protected:
    bool m_need_reinit;
    bool m_need_update_scroll;
    void ClearAllInfo() {};

    bool OnButtonClick(CUI3tButton* btn) {};
    bool OnStaticFocus(CUIStatic* pStatic) {};
    bool OnStaticFocusLost(CUIStatic* pStatic) {};

    void PrepareSmallCharInfo() {};

    void ShowCharInfo() { UI_small_char_info.Show(true); }
    void HideCharInfo() { UI_small_char_info.Show(false); }
};


// Маленький фрейм, который высвечивается при наведении на предмет. Оба классса бы потом вынести отсюда, потому что они нужны будут везде
// class CUIItemSmallInfo;

// Отвечает за уи контейнера
/* class CUIItemContainer : public CUIDialogWnd
{
private:
    typedef CUIDialogWnd inherited;

public:
    CUIItemContainer();
    virtual ~CUIItemContainer();

    virtual void Init();

    virtual bool StopAnyMove();

    virtual void SendMessage(CUIWindow* pwnd, s16 msg, void* pData);
    virtual bool OnMouse(float x, float y, EUIMessages mouse_action);
    virtual bool OnKeyboard(int dik, EUIMessages keyboard_action);

    virtual void Update();
    virtual void Draw();

    virtual void Show();
    virtual void Hide();

    void HideSlotHighlight();
    void ShowSlotHighlight();

    void HideInventoryArts();
    void ShowInventoryArts();

protected:
    enum eContainerSound
    {

    };


    void PlaySnd(eContainerSound a);
};
*/