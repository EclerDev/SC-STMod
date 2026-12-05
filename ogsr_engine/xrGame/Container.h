#pragma once

#pragma once
#include "inventory_item.h"
#include "Artifact.h"
#include "ui/UIDialogWnd.h"
#include "ui/UIScrollBar.h"
#include "ui/UIScrollView.h"
#include "physic_item.h"
#include "SC_UI.h"
#include "SSCArtefactInfo.h"



enum eContainerType
{
    eCompactCont,
    eStandartCont,
    eVmestCont,
    eBigCont,
    eLightBag,
    eStandBag,
    eHeavyBag
};


class CSCItemContainer : public CInventoryItem
{
private:
    typedef CInventoryItem inherited;

private:
    CPhysicItem* m_physic_item;

public:
    CSCItemContainer();
    virtual ~CSCItemContainer() {};
    virtual DLL_Pure* _construct();
    virtual CSCItemContainer* cast_container_item() { return this; }

    virtual void Load(LPCSTR section);
    virtual bool Useful() const;

    virtual BOOL net_Spawn(CSE_Abstract* DC);

    virtual void OnH_B_Independent(bool just_before_destroy);
    virtual void UseBy(CEntityAlive* npc) {};

protected:
    int m_afSlots;
    float m_fInsideDefence;
    float m_fEffective;
    //Пока что будем просто текстом писать тип контейнера. Имеет ли оно вообще сейчас какой-то смысл?

    // Защита от отдельных заражений
    CItemInfection item_infection;
    CItemChar item_char;

public:
    float* GetInfection(EInfection type) { return item_infection.GetInfection(type); };
    float* GetChar(EItemChar type) { return item_char.GetChar(type); };

    float GetContainerDefence() { return m_fInsideDefence; };
    float GetContainerEffective() { return m_fEffective; };
    int GetContainerArtSlots() { return m_afSlots; };
};


class CContainerItemObject : public CSCItemContainer, public CPhysicItem
{
public:
    CContainerItemObject();
    virtual ~CContainerItemObject();
    virtual DLL_Pure* _construct();

public:
    virtual CPhysicsShellHolder* cast_physics_shell_holder() { return this; }
    virtual CInventoryItem* cast_inventory_item() { return this; }
    virtual CAttachableItem* cast_attachable_item() { return this; }
    virtual CWeapon* cast_weapon() { return 0; }
    virtual CFoodItem* cast_food_item() { return 0; }
    virtual CMissile* cast_missile() { return 0; }
    virtual CHudItem* cast_hud_item() { return 0; }
    virtual CWeaponAmmo* cast_weapon_ammo() { return 0; }
    virtual CGameObject* cast_game_object() { return this; }

public:
    virtual void Load(LPCSTR section);
    virtual void Hit(SHit* pHDS);

    virtual void OnH_B_Independent(bool just_before_destroy);
    virtual void OnH_A_Independent();
    virtual void OnH_B_Chield();
    virtual void OnH_A_Chield();
    virtual void UpdateCL();
    virtual void OnEvent(NET_Packet& P, u16 type);
    virtual BOOL net_Spawn(CSE_Abstract* DC);
    virtual void net_Destroy();
    virtual void net_Export(CSE_Abstract* E);
    virtual void save(NET_Packet& output_packet);
    virtual void load(IReader& input_packet);
    virtual BOOL net_SaveRelevant() { return TRUE; }
    virtual void renderable_Render(u32 context_id, IRenderable* root) override;
    virtual void reload(LPCSTR section);
    virtual void reinit();
    virtual void activate_physic_shell();
    virtual void on_activate_physic_shell();

public:
    virtual u32 ef_weapon_type() const;
    virtual bool Useful() const;
};





class CSCArtefactContainer : public CContainerItemObject
{
    using inherited = CContainerItemObject;

public:
    virtual BOOL net_Spawn(CSE_Abstract* DC);
    virtual void net_Export(CSE_Abstract* DC);

    virtual CGameObject* cast_game_object() override { return this; }
    virtual CInventoryItem* cast_inventory_item() override { return this; }

    bool PutItem(SArtefactInfo item);
    bool RemoveItem(SArtefactInfo item);
    u32 GetFreeSlot();
    SArtefactInfo GetArtefactInfo(u32 index);
    u32 GetSize() { return m_artefacts.size(); }
    SArtefactInfo GetInfo(u32 index) { return m_artefacts[index]; }

protected:
    xr_vector<SArtefactInfo> m_artefacts;
};







