// #+# Класс контейнеров

#include "stdafx.h"
#include "Container.h"
#include "physic_item.h"
#include "Level.h"
#include "entity_alive.h"
#include "EntityCondition.h"
#include "InventoryOwner.h"
#include "Artifact.h"
#include "PhysicsShell.h"
#include "ui/UIXmlInit.h"
#include "ui/UIDialogWnd.h"
#include "ui/UIScrollBar.h"
#include "ui/UIScrollView.h"

#include "Actor.h"
#include "ActorCondition.h"
#include "string_table.h"
#include "inventory_item.h"
#include "inventory_item_object.h"
#include "xrserver_objects_alife_items.h"
#include "alife_simulator.h"
#include "game_sv_single.h"


CSCItemContainer::CSCItemContainer()
{ 
    m_afSlots = 0; 
    m_fInsideDefence = 0.f;
    m_fEffective = 0.f;

    m_physic_item = 0;
}

DLL_Pure* CSCItemContainer::_construct()
{
    m_physic_item = smart_cast<CPhysicItem*>(this);
    return (inherited::_construct());
}

void CSCItemContainer::Load(LPCSTR section) 
{ 
    inherited::Load(section);
  
    m_afSlots = pSettings->r_u32(section, "artefact_slots");
    m_fInsideDefence = pSettings->r_float(section, "container_defence");
    m_fEffective = pSettings->r_float(section, "container_effective");

    if (pSettings->r_string(section, "infection_defence"))
        item_infection.LoadInfection(pSettings->r_string(section, "infection_defence"), pSettings);

    if (pSettings->r_string(section, "bag_add_params"))
        item_char.LoadChar(pSettings->r_string(section, "bag_add_params"), pSettings);


}

BOOL CSCItemContainer::net_Spawn(CSE_Abstract* DC) 
{ 
    if (!inherited::net_Spawn(DC)) 
        return false;

    return TRUE;
}

bool CSCItemContainer::Useful() const
{
    if (!inherited::Useful())
        return false; 

    return true;
}

void CSCItemContainer::OnH_B_Independent(bool just_before_destroy)
{ 
    if (!Useful())
    {
        object().setVisible(false);
        object().setEnabled(false);
        if (m_physic_item)
            m_physic_item->m_ready_to_destroy = true;
    }

    inherited::OnH_B_Independent(just_before_destroy);
}


CContainerItemObject::CContainerItemObject() {}

CContainerItemObject::~CContainerItemObject() {}

DLL_Pure* CContainerItemObject::_construct()
{
    CSCItemContainer::_construct();
    CPhysicItem::_construct();
    return this;
}

void CContainerItemObject::Load(LPCSTR section)
{
    CPhysicItem::Load(section);
    CSCItemContainer::Load(section);
}

void CContainerItemObject::Hit(SHit* pHDS)
{
    CPhysicItem::Hit(pHDS);
    CSCItemContainer::Hit(pHDS);
}

void CContainerItemObject::OnH_A_Independent()
{
    CSCItemContainer::OnH_A_Independent();
    CPhysicItem::OnH_A_Independent();
    // If we are dropping used item before removing - don't show it
    if (!Useful())
    {
        setVisible(false);
        setEnabled(false);
    }
}

void CContainerItemObject::OnH_B_Independent(bool just_before_destroy)
{
    CSCItemContainer::OnH_B_Independent(just_before_destroy);
    CPhysicItem::OnH_B_Independent(just_before_destroy);
}

void CContainerItemObject::OnH_B_Chield()
{
    CPhysicItem::OnH_B_Chield();
    CSCItemContainer::OnH_B_Chield();
}

void CContainerItemObject::OnH_A_Chield()
{
    CPhysicItem::OnH_A_Chield();
    CSCItemContainer::OnH_A_Chield();
}

void CContainerItemObject::UpdateCL()
{
    CPhysicItem::UpdateCL();
    CSCItemContainer::UpdateCL();
}

void CContainerItemObject::OnEvent(NET_Packet& P, u16 type)
{
    CPhysicItem::OnEvent(P, type);
    CSCItemContainer::OnEvent(P, type);
}

BOOL CContainerItemObject::net_Spawn(CSE_Abstract* DC)
{
    BOOL res = CPhysicItem::net_Spawn(DC);
    CSCItemContainer::net_Spawn(DC);
    return (res);
}

void CContainerItemObject::net_Destroy()
{
    CSCItemContainer::net_Destroy();
    CPhysicItem::net_Destroy();
}

void CContainerItemObject::net_Export(CSE_Abstract* E) {CSCItemContainer::net_Export(E);}

void CContainerItemObject::save(NET_Packet& packet)
{
    CPhysicItem::save(packet);
    CSCItemContainer::save(packet);
}

void CContainerItemObject::load(IReader& packet)
{
    CPhysicItem::load(packet);
    CSCItemContainer::load(packet);
}

void CContainerItemObject::renderable_Render(u32 context_id, IRenderable* root)
{
    CPhysicItem::renderable_Render(context_id, root);
    CSCItemContainer::renderable_Render(context_id, root);
}

void CContainerItemObject::reload(LPCSTR section)
{
    CPhysicItem::reload(section);
    CSCItemContainer::reload(section);
}

void CContainerItemObject::reinit()
{
    CSCItemContainer::reinit();
    CPhysicItem::reinit();
}

void CContainerItemObject::activate_physic_shell() { CSCItemContainer::activate_physic_shell(); }

void CContainerItemObject::on_activate_physic_shell() { CPhysicItem::activate_physic_shell(); }

u32 CContainerItemObject::ef_weapon_type() const { return (0); }

bool CContainerItemObject::Useful() const { return (CSCItemContainer::Useful()); }



BOOL CSCArtefactContainer::net_Spawn(CSE_Abstract* DC)
{
    if (!inherited::net_Spawn(DC))
        return FALSE;

    auto container = smart_cast<CSE_SC_ArtContainer*>(DC);
    VERIFY(container);

    m_artefacts = container->m_artefacts;

    setVisible(TRUE);
    setEnabled(TRUE);

    return TRUE;
}

void CSCArtefactContainer::net_Export(CSE_Abstract* E)
{
    inherited::net_Export(E);
    auto container = smart_cast<CSE_SC_ArtContainer*>(E);
    VERIFY(container);
    
    container->m_artefacts = m_artefacts;
}

bool CSCArtefactContainer::PutItem(SArtefactInfo art_info) 
{ 
    if (m_artefacts.size() >= m_afSlots)
        return false;


    SArtefactInfo info;
    info.section = art_info.section;
    info.artefact_power = art_info.artefact_power;
    info.artefact_upgrade = art_info.artefact_upgrade;
    info.artefact_cond = art_info.artefact_cond;

    m_artefacts.push_back(info);


   

    auto cli_obj = smart_cast<CGameObject*>(Level().Objects.net_Find(art_info.obj_id));
    cli_obj->DestroyObject();

    return true;
}

#include "ai_space_inline.h"
#include "ai_object_location.h"

bool CSCArtefactContainer::RemoveItem(SArtefactInfo art_info)
{
    shared_str item_section = art_info.section;

    for (auto it = m_artefacts.begin(); it != m_artefacts.end(); ++it)
    {
        if (it->section == item_section)
        {
            auto tpGame = smart_cast<game_sv_Single*>(Level().Server->game);

            NET_Packet packet;
            packet.w_begin(M_SPAWN);
            packet.w_stringZ(item_section.c_str());

            CSE_Abstract* item =
                tpGame->alife().spawn_item(item_section.c_str(), Actor()->Position(), Actor()->ai_location().level_vertex_id(), Actor()->ai_location().game_vertex_id(), 0, false);
            item->Spawn_Write(packet, FALSE);
            tpGame->alife().server().FreeID(item->ID, 0);
            F_entity_Destroy(item);

            ClientID clientID;
            clientID.set(0xffff);

            u16 dummy;
            packet.r_begin(dummy);
            VERIFY(dummy == M_SPAWN);
            tpGame->alife().server().Process_spawn(packet, clientID);

            m_artefacts.erase(it);
            return true;
        }
    }
    return false;
}

SArtefactInfo CSCArtefactContainer::GetArtefactInfo(u32 index)
{
    return m_artefacts[index];
}

u32 CSCArtefactContainer::GetFreeSlot()
{
   // for (const auto& artefact : m_artefacts)
   // {
  //      //здесь добавим логику того, что занят слот или нет
   //     return 1;
   // }

    return 0;
}
