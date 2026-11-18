#pragma once
#include "stdafx.h"
#include "ui/UIDialogWnd.h"
#include "ui/UIStatic.h"
#include "Container.h"
#include <sstream>
#include <iomanip>
#include <xrstring.h>
#include "SC_UI.h"
#include "string_table.h"
#include "Actor.h"
#include "inventory_item.h"
#include "Artifact.h"
#include "ui/UIScrollBar.h"
#include "ui/UIScrollView.h"
#include "ui/UIWindow.h"
#include "ui/UIButton.h"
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

// Отвечает за единичную ячейки в уи контейнера
class CUIItemContainerArtCell : public CUIWindow, public CUIWndCallback
{
private:
    using inherited = CUIWindow;

public:
    CUIItemContainerArtCell();
    virtual ~CUIItemContainerArtCell();

    virtual void Init();

    void SetArtefact(SArtefactInfo info);
    void RemoveArtefact();
    SArtefactInfo* GetArtefact() { return m_item_info; }
    bool HasItem() { return m_item_info != nullptr; }

    virtual void SendMessage(CUIWindow* pWnd, s16 msg, void* pData);
    void SetCornerColor(u32 color) { UI_corner.SetColor(color); }
    void SetBackColor(u32 color) { UI_color_back.SetColor(color); }

    void SetItemIcon(LPCSTR tex_name) { UI_item_icon.InitTexture(tex_name); };


    void OnMainButton(CUIWindow* w, void* d);
    void OnUpButton(CUIWindow* w, void* d);

protected:
    CUIStatic UI_back;
    CUIStatic UI_corner;
    CUIStatic UI_color_back;
    CUIStatic UI_item_icon;

    CUIButton UI_main_btn;
    CUIButton UI_up_btn;

    SArtefactInfo* m_item_info = nullptr;
};



// Надо с названием будет что-то подумать. Это ячейки, которые выскакивают при замене артефакта
class CUIitemContainerCellOffer : public CUIWindow, public CUIWndCallback
{
private:
    using inherited = CUIWindow;

public:
    CUIitemContainerCellOffer();
    virtual ~CUIitemContainerCellOffer();

    virtual void Init();
    virtual void SendMessage(CUIWindow* pWnd, s16 msg, void* pData);

    void SetNullCell();

    void PrepareCell(SArtefactInfo info);
    SArtefactInfo* GetArtefact() { return m_item_info; }
    bool HasItem() { return m_item_info != nullptr; }

    void OnBtn(CUIWindow* w, void* d);

protected:
    CUIStatic UI_back;
    CUIStatic UI_corner;
    CUIStatic UI_color_back;
    CUIStatic UI_item_icon;

    CUIButton UI_btn;

    SArtefactInfo* m_item_info = nullptr;
};

// Большой фрейм с полной информацией об предмете и его характектеристиках
class CUIItemContainerInfo : public CUIDialogWnd, public CUIWndCallback
{
private:
    typedef CUIDialogWnd inherited;

public:
    CUIItemContainerInfo();
    virtual ~CUIItemContainerInfo();

    virtual void Init();

    void SetCommonInfo(CSCArtefactContainer* item);
    void ClearCommonInfo();

    void SetContainerInfo(CSCArtefactContainer* item);
    void ClearContainerInfo();

    void SetInfectionInfo(CSCArtefactContainer* item);
    void ClearInfectionInfo();

    void SetFinalCharInfo(CSCArtefactContainer* item);
    void ClearFinalCharInfo();

    void SetArtCells(CSCArtefactContainer* item);
    void ClearArtCells();

    void SetArtCells2();
    void ClearArtCells2();

    void OnArtCellClick();
    void OnOfferCellClick(CUIitemContainerCellOffer* offer_cell);

    void ReinitCells();

    virtual void SendMessage(CUIWindow* pWnd, s16 msg, void* pData);
    virtual bool OnMouse(float x, float y, EUIMessages mouse_action) override;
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
    xr_vector<CUIItemContainerArtCell*> UI_art_cells;
    xr_vector<CUIitemContainerCellOffer*> UI_art_cells_2;

    CActor* owner = nullptr;
    CSCArtefactContainer* active_item = nullptr;

protected:
    bool m_need_reinit;
    bool m_need_update_scroll;

    CUIItemContainerArtCell* m_active_cell = nullptr;
    void ClearAllInfo() {};

    bool OnButtonClick(CUI3tButton* btn) {};
    bool OnStaticFocus(CUIStatic* pStatic) {};
    bool OnStaticFocusLost(CUIStatic* pStatic) {};

    void PrepareSmallCharInfo() {};

    void ShowCharInfo() { UI_small_char_info.Show(true); }
    void HideCharInfo() { UI_small_char_info.Show(false); }

private:
    float m_art_cell_x = 0.f;
    float m_art_offer_cell_x = 0.f;

    bool m_is_offer_cells_show = false;

};


// Маленький фрейм, который высвечивается при наведении на предмет. Оба классса бы потом вынести отсюда, потому что они нужны будут везде
/*
class CUIItemSmallInfo : public CUIWindow
{
private:
    typedef CUIWindow inherited;

public:
    CUIItemSmallInfo();
    virtual ~CUIItemSmallInfo();

    void Init();
    virtual void Update() override;
    virtual void Draw() override;
    virtual void Show(PIItem* item);
    virtual void Hide();

protected:
    CUIStatic UI_back;
    CUIStatic UI_
};
*/






class CUIitemContainerCellStruct
{
public:
    void AddElement(CArtefact* item);
    void GetElement();
    void ClearElement();
    void AddNullElement(); // пустая ячейка, которая отвечает за снятие артефакта, если такой есть в слоте. Если в слоте нет ничего, то и элемента этого нет
    void Clear();


    //Пока надо подумать как реализовать
    void HideNullElement();
    void ShowNullElement();

    void SortElements();

protected:
    u8 m_iMax_row;
    u8 m_iMax_row_elem;
    u8 m_iNext_row;
    u8 m_iNext_line;

    xr_vector<CUIitemContainerCellOffer*> m_elements;
};
