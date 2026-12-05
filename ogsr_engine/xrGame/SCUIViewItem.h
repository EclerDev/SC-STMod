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


// Отвечает за единичную ячейки в уи контейнера
class CUIItemContainerArtCell : public CUIWindow, public CUIWndCallback
{
private:
    using inherited = CUIWindow;

public:
    CUIItemContainerArtCell();
    virtual ~CUIItemContainerArtCell();

    virtual void Init();

    void SetArtefact(const SArtefactInfo& info);
    void RemoveArtefact();
    SArtefactInfo* GetArtefact() { return m_has_item ? &m_item_info : nullptr; }
    bool HasItem() { return m_has_item; }

    virtual void SendMessage(CUIWindow* pWnd, s16 msg, void* pData);
    void SetCornerColor(u32 color) { UI_corner.SetColor(color); }
    void SetBackColor(u32 color) { UI_color_back.SetColor(color); }

    void SetItemIcon(LPCSTR tex_name) { UI_item_icon.InitTexture(tex_name); };


    void OnMainButton(CUIWindow* w, void* d);
    void OnUpButton(CUIWindow* w, void* d);

    void OnCellFocus(CUIWindow* w, void* d);
    void OnCellFocusLost(CUIWindow* w, void* d);

protected:
    CUIStatic UI_back;
    CUIStatic UI_corner;
    CUIStatic UI_color_back;
    CUIStatic UI_item_icon;

    CUIButton UI_main_btn;
    CUIButton UI_up_btn;

    SArtefactInfo m_item_info;
    bool m_has_item = false;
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

    void PrepareCell(const SArtefactInfo& info);
    SArtefactInfo* GetArtefact() { return m_has_item ? &m_item_info : nullptr; }
    bool HasItem() { return m_has_item; }

    void OnBtn(CUIWindow* w, void* d);

    void OnCellFocus(CUIWindow* w, void* d);
    void OnCellFocusLost(CUIWindow* w, void* d);

protected:
    CUIStatic UI_back;
    CUIStatic UI_corner;
    CUIStatic UI_color_back;
    CUIStatic UI_item_icon;

    CUIButton UI_btn;

    SArtefactInfo m_item_info;
    bool m_has_item = false;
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
    void ReinitInfo();

    void SetCommonInfo(CSCArtefactContainer* item);
    void ClearCommonInfo();

    void SetContainerInfo(CSCArtefactContainer* item);
    void ClearContainerInfo();

    void SetInfectionInfo(CSCArtefactContainer* item);
    void ClearInfectionInfo();

    void SetFinalCharInfo(CSCArtefactContainer* item);
    void ClearFinalCharInfo();

    void SetArtefactInfo(CSCArtefactContainer* item);
    void ClearArtefactInfo();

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
