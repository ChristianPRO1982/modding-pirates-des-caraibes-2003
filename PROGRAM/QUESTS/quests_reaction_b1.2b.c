// B1.2b - La Lettre derobee

#define B12B_HEADER "PJ_B1_2B"
#define B12B_TRANS_SUBQUEST "B1.2b"

#event_handler(EVENT_SEA_LOGIN, "B12B_FrigateOnSeaLogin");

#define B12B_GROUP_CAPTAINS "B12B_NAVAL_CAPTAINS"
#define B12B_GROUP_PRIESTS "B12B_SHANGO_PRIESTS"
#define B12B_NPC_RITUAL_PRIEST "PJ_B1_2_RitualPriest"

#define B12B_STATUS_NOT_STARTED "not_started"
#define B12B_STATUS_DOUWESEN_INQUIRY "douwesen_inquiry"
#define B12B_STATUS_DOUWESEN_SPY "douwesen_spy"
#define B12B_STATUS_FRENCH_GOVERNOR "french_governor"
#define B12B_STATUS_FRENCH_SPY "french_spy"
#define B12B_STATUS_RETURN_SILEHARD "return_silehard"
#define B12B_STATUS_NAVAL_ASSAULT "naval_assault"
#define B12B_STATUS_RITUAL_CAVE "ritual_cave"
#define B12B_STATUS_PRIESTS_DEAD "priests_dead"
#define B12B_STATUS_COMPLETED "completed"
#define B12B_STATUS_CLOSED "closed"

#define B12B_EVENT_MALCOLM_HINT "PJ_B1_2B_MALCOLM_HINT"
#define B12B_EVENT_WITNESS1 "PJ_B1_2B_WITNESS1"
#define B12B_EVENT_WITNESS2 "PJ_B1_2B_WITNESS2"
#define B12B_EVENT_WITNESS3 "PJ_B1_2B_WITNESS3"
#define B12B_EVENT_FRENCH_GOVERNOR "PJ_B1_2B_FRENCH_GOVERNOR"
#define B12B_EVENT_FRENCH_SPY "PJ_B1_2B_FRENCH_SPY"
#define B12B_EVENT_SILEHARD_DESTINATION "PJ_B1_2B_SILEHARD_DESTINATION"
#define B12B_EVENT_NAVAL_SCENE "PJ_B1_2B_NAVAL_SCENE"
#define B12B_EVENT_NAVAL_FIGHT "PJ_B1_2B_NAVAL_FIGHT"
#define B12B_EVENT_NAVAL_DONE "PJ_B1_2B_NAVAL_DONE"
#define B12B_EVENT_RITUAL_SCENE "PJ_B1_2B_RITUAL_SCENE"
#define B12B_EVENT_PRIEST_FIGHT "PJ_B1_2B_PRIEST_FIGHT"
#define B12B_EVENT_PRIESTS_DONE "PJ_B1_2B_PRIESTS_DONE"
#define B12B_EVENT_FINAL_REPORT "PJ_B1_2B_FINAL_REPORT"
#define B12B_EVENT_WAR_TIMER_READY "PJ_B1_2B_WAR_TIMER_READY"

bool B12B_HasFleetDestroyed()
{
	ref pchar = GetMainCharacter();
	return CheckAttribute(pchar, "quest_b1_2b_fleet_destroyed") && sti(pchar.quest_b1_2b_fleet_destroyed) == true;
}

void B12B_SetReloadEnabled(string locationId, string reloadId, bool enabled)
{
	int locIdx = FindLocation(locationId);

	if (locIdx < 0)
	{
		return;
	}

	if (enabled)
	{
		Locations[locIdx].reload.(reloadId).disable = 0;
	}
	else
	{
		Locations[locIdx].reload.(reloadId).disable = 1;
	}
}

bool B12B_CanReachRitual()
{
	ref pchar = GetMainCharacter();

	if (!CheckAttribute(pchar, "quest_b1_2b_silehard_location_known"))
	{
		return false;
	}
	return sti(pchar.quest_b1_2b_silehard_location_known) == true;
}

void B12B_OpenRitualRoute()
{
	if (!B12B_CanReachRitual())
	{
		return;
	}

	Island_SetReloadEnableLocal("IslaMuelle", "reload_2", true);
	B12B_SetReloadEnabled("Muelle_shore_02", "l1", true);
	B12B_SetReloadEnabled("Muelle_shore_02", "l3", true);
	B12B_SetReloadEnabled("Muelle_Cave", "l1", true);
}

void B12B_ResetFakeGuardPresentation()
{
	ref guard1;
	ref guard2;
	ref chief;

	guard1 = characterFromID(B12_NPC_GUARD1);
	guard2 = characterFromID(B12_NPC_GUARD2);
	chief = characterFromID(B12_NPC_GUARD_CHIEF);

	B12_SetModel(guard1, "soldier_eng2", "man");
	B12_SetModel(guard2, "soldier_eng3", "man");
	B12_SetModel(chief, "offic_eng", "man");

	B12_SetDialogFile(B12_NPC_GUARD1, B12_DIALOG_FILE_GUARD);
	B12_SetDialogFile(B12_NPC_GUARD2, B12_DIALOG_FILE_GUARD);
	B12_SetDialogFile(B12_NPC_GUARD_CHIEF, B12_DIALOG_FILE_GUARD_CHIEF);

	B12_SetDialogNode(B12_NPC_GUARD1, "First time");
	B12_SetDialogNode(B12_NPC_GUARD2, "First time");
	B12_SetDialogNode(B12_NPC_GUARD_CHIEF, "First time");

	LAi_SetGuardianType(guard1);
	LAi_SetGuardianType(guard2);
	LAi_SetGuardianType(chief);
}

void B12B_ClearNavalDeathHooks()
{
	ref pchar = GetMainCharacter();

	DeleteAttribute(pchar, "quest.PJ_B1_2B_NAVAL_CAPTAIN1_DEAD");
	DeleteAttribute(pchar, "quest.PJ_B1_2B_NAVAL_CAPTAIN2_DEAD");
}

void B12B_CleanupNavalDefense()
{
	B12B_ClearNavalDeathHooks();
	if (Group_FindGroup(B12B_GROUP_CAPTAINS) >= 0)
	{
		Group_DeleteGroup(B12B_GROUP_CAPTAINS);
	}
	if (B11_HasNpc(B12_NPC_CAPTAIN1))
	{
		SetCharacterShipLocation(characterFromID(B12_NPC_CAPTAIN1), "none");
		B11_HideNpc(B12_NPC_CAPTAIN1);
	}
	if (B11_HasNpc(B12_NPC_CAPTAIN2))
	{
		SetCharacterShipLocation(characterFromID(B12_NPC_CAPTAIN2), "none");
		B11_HideNpc(B12_NPC_CAPTAIN2);
	}
}

bool B12B_AreNavalCaptainsDead()
{
	if (!B11_HasNpc(B12_NPC_CAPTAIN1) || !B11_HasNpc(B12_NPC_CAPTAIN2))
	{
		return false;
	}

	return LAi_IsDead(characterFromID(B12_NPC_CAPTAIN1)) && LAi_IsDead(characterFromID(B12_NPC_CAPTAIN2));
}

int B12B_FindFreeQuestCharacterSlot()
{
	ref npc;

	// Use a permanent slot below the boarding and encounter characters.
	for (int i = BOARDING_CHARACTERS - 1; i > 0; i--)
	{
		npc = GetCharacter(i);
		if (npc.id == "0")
		{
			return i;
		}
	}
	return -1;
}

void B12B_ConfigureFrigateCombat(ref captain)
{
	captain.Ship.Cannons.Type = CANNON_TYPE_CANNON_LBS24;
	captain.perks.list.ShipDefenseProfessional = true;
}

int B12B_GetFrigateCaptainIndex()
{
	int captainIndex = GetCharacterIndex(B12_NPC_CAPTAIN1);
	ref captain;

	if (captainIndex >= 0)
	{
		return captainIndex;
	}
	captainIndex = B12B_FindFreeQuestCharacterSlot();
	if (captainIndex < 0)
	{
		Trace("PJ B1.2b: no free slot for the frigate captain");
		return -1;
	}

	captain = GetCharacter(captainIndex);
	captain.id = B12_NPC_CAPTAIN1;
	captain.name = "Cornelis";
	captain.lastname = "van der Velde";
	captain.model = "offic_hol";
	captain.model.animation = "man";
	captain.nation = HOLLAND;
	captain.rank = 25;
	captain.skill.Leadership = 9;
	captain.skill.Fencing = 8;
	captain.skill.Sailing = 10;
	captain.skill.Accuracy = 9;
	captain.skill.Cannons = 10;
	captain.skill.Grappling = 5;
	captain.skill.Repair = 8;
	captain.skill.Defence = 9;
	captain.skill.Commerce = 3;
	captain.skill.Sneak = 3;
	captain.Ship.Type = SHIP_FRIGATE_HOLLAND;
	captain.Ship.Name = "Furie de Shango";
	captain.Ship.Stopped = false;
	B12B_ConfigureFrigateCombat(captain);
	SetBaseShipData(captain);
	LAi_NoRebirthEnable(captain);
	return captainIndex;
}

void B12B_PrepareNavalDefense()
{
	ref pchar = GetMainCharacter();
	ref captain;
	int captainIndex;

	if (!B12B_CanReachRitual() || !B12B_IsStarted() || B12B_IsCompleted())
	{
		return;
	}
	if (B12B_HasFleetDestroyed() || CheckAttribute(pchar, "quest_b1_2b_naval_prepared"))
	{
		return;
	}

	captainIndex = B12B_GetFrigateCaptainIndex();
	if (captainIndex < 0)
	{
		return;
	}
	captain = GetCharacter(captainIndex);
	if (LAi_IsDead(captain))
	{
		return;
	}
	if (Group_CreateGroup(B12B_GROUP_CAPTAINS) < 0)
	{
		return;
	}

	Character_SetAbordageEnable(captain, false);
	SetCharacterRelationBoth(captainIndex, GetMainCharacterIndex(), RELATION_ENEMY);
	Group_AddCharacter(B12B_GROUP_CAPTAINS, B12_NPC_CAPTAIN1);
	Group_SetGroupCommander(B12B_GROUP_CAPTAINS, B12_NPC_CAPTAIN1);
	Group_SetAddress(B12B_GROUP_CAPTAINS, "IslaMuelle", "Quest_Ships", "Quest_Ship_2");
	Group_SetPursuitGroup(B12B_GROUP_CAPTAINS, PLAYER_GROUP);
	Group_SetTaskAttack(B12B_GROUP_CAPTAINS, PLAYER_GROUP);
	Group_LockTask(B12B_GROUP_CAPTAINS);

	pchar.quest_b1_2b_naval_prepared = true;
	Log_SetStringToLog("PJ B1.2b: Dutch frigate prepared");
}

void B12B_FrigateOnSeaLogin()
{
	ref pchar = GetMainCharacter();
	ref captain;

	if (!B12B_CanReachRitual() || !B12B_IsStarted() || B12B_IsCompleted())
	{
		return;
	}
	if (pchar.location != "IslaMuelle")
	{
		return;
	}

	B12B_OpenRitualRoute();
	B12B_PrepareNavalDefense();
	if (CheckAttribute(pchar, "quest_b1_2b_naval_prepared") && B11_HasNpc(B12_NPC_CAPTAIN1))
	{
		captain = characterFromID(B12_NPC_CAPTAIN1);
		if (!LAi_IsDead(captain))
		{
			B12B_ConfigureFrigateCombat(captain);
			AddQuestRecord(B12B_HEADER, "7");
		}
	}
}

string B12B_GetStatus()
{
	ref pchar = GetMainCharacter();

	if (!CheckAttribute(pchar, "quest_b1_2b_status") || pchar.quest_b1_2b_status == "")
	{
		return B12B_STATUS_NOT_STARTED;
	}
	return pchar.quest_b1_2b_status;
}

string B12B_GetPublishedStep(string status)
{
	if (status == B12B_STATUS_NOT_STARTED || status == "")
	{
		return B1_STEP_NONE;
	}
	if (status == B12B_STATUS_COMPLETED || status == B12B_STATUS_CLOSED)
	{
		return B1_STEP_COMPLETED;
	}
	return status;
}

bool B12B_CanPublishToTransverseState()
{
	return !B1_IsAnotherSubquestActive(B12B_TRANS_SUBQUEST);
}

void B12B_PublishTransverseState(string status)
{
	string step = B12B_GetPublishedStep(status);

	if (step == B1_STEP_NONE)
	{
		return;
	}
	if (!B12B_CanPublishToTransverseState())
	{
		return;
	}

	B1_SetState(B12B_TRANS_SUBQUEST, step);
}

void B12B_SetStatus(string status)
{
	ref pchar = GetMainCharacter();

	pchar.quest_b1_2b_status = status;
	B12B_PublishTransverseState(status);
}

bool B12B_IsStarted()
{
	string status = B12B_GetStatus();
	return status != B12B_STATUS_NOT_STARTED && status != B12B_STATUS_CLOSED;
}

bool B12B_IsCompleted()
{
	string status = B12B_GetStatus();
	return status == B12B_STATUS_COMPLETED || status == B12B_STATUS_CLOSED;
}

bool B12B_IsTransverseActive()
{
	return B1_IsSubquestActive(B12B_TRANS_SUBQUEST);
}

bool B12B_IsTransverseCompleted()
{
	return B1_IsSubquestCompleted(B12B_TRANS_SUBQUEST);
}

void B12B_SyncTransverseState()
{
	B12B_PublishTransverseState(B12B_GetStatus());
}

int B12B_GetWitnessCount()
{
	ref pchar = GetMainCharacter();

	if (!CheckAttribute(pchar, "quest_b1_2b_douwesen_witnesses"))
	{
		return 0;
	}
	return sti(pchar.quest_b1_2b_douwesen_witnesses);
}

void B12B_SetWitnessCount(int count)
{
	ref pchar = GetMainCharacter();

	pchar.quest_b1_2b_douwesen_witnesses = count;
}

bool B12B_HasWitness(string witnessId)
{
	ref pchar = GetMainCharacter();
	string attrName = "quest_b1_2b_witness_" + witnessId;

	return CheckAttribute(pchar, attrName) && sti(pchar.(attrName)) == true;
}

void B12B_MarkWitness(string witnessId)
{
	ref pchar = GetMainCharacter();
	string attrName = "quest_b1_2b_witness_" + witnessId;

	pchar.(attrName) = true;
}

void B12B_ResetRuntime()
{
	ref pchar = GetMainCharacter();

	DeleteAttribute(pchar, "quest_b1_2b_malcolm_hint");
	DeleteAttribute(pchar, "quest_b1_2b_douwesen_witnesses");
	DeleteAttribute(pchar, "quest_b1_2b_witness_PJ_B1_2_DouwesenWitness1");
	DeleteAttribute(pchar, "quest_b1_2b_witness_PJ_B1_2_DouwesenWitness2");
	DeleteAttribute(pchar, "quest_b1_2b_witness_PJ_B1_2_DouwesenWitness3");
	DeleteAttribute(pchar, "quest_b1_2b_french_spy_met");
	DeleteAttribute(pchar, "quest_b1_2b_silehard_location_known");
	DeleteAttribute(pchar, "quest_b1_2b_fleet_destroyed");
	DeleteAttribute(pchar, "quest_b1_2b_priests_dead");
	DeleteAttribute(pchar, "quest_b1_2b_naval_scene_started");
	DeleteAttribute(pchar, "quest_b1_2b_ritual_fight_started");
	DeleteAttribute(pchar, "quest.PJ_B1_2B_RITUAL_COMBAT");
	DeleteAttribute(pchar, "quest_b1_2b_naval_prepared");
	DeleteAttribute(pchar, "quest_b1_2b_war_timer_started");
	DeleteAttribute(pchar, "quest_b1_3_available");
	B12B_ClearNavalDeathHooks();
	B12B_CleanupNavalDefense();
	B12B_ResetFakeGuardPresentation();
	B12_HideCoreB12Npcs();
	B11_HideNpc(B12_NPC_SPY);
}

void B12B_StartDouwesenSpyScene()
{
	ref pchar = GetMainCharacter();
	ref spy;
	float x, y, z;
	string locator;

	if (B12B_GetStatus() != B12B_STATUS_DOUWESEN_SPY)
	{
		return;
	}
	if (!B11_HasNpc(B12_NPC_SPY) || !IsEntity(loadedLocation))
	{
		return;
	}
	if (loadedLocation.id != "Douwesen_town")
	{
		return;
	}
	if (!GetCharacterPos(pchar, &x, &y, &z))
	{
		return;
	}

	locator = LAi_FindNearestFreeLocator("goto", x, y, z);
	if (locator == "")
	{
		return;
	}

	spy = characterFromID(B12_NPC_SPY);
	B12_SetModel(spy, "brodyaga", "man");
	B12_SetDialogFile(B12_NPC_SPY, B12_DIALOG_FILE_SPY);
	B12_SetDialogNode(B12_NPC_SPY, "B1_2B_ragged_briefing");
	RemoveCharacterEquip(spy, BLADE_ITEM_TYPE);
	RemoveCharacterEquip(spy, GUN_ITEM_TYPE);
	LAi_SetStayTypeNoGroup(spy);

	if (ChangeCharacterAddressGroup(spy, loadedLocation.id, "goto", locator))
	{
		DialogMain(spy);
	}
}

void B12B_FinishDouwesenSpyScene()
{
	if (B12B_GetStatus() != B12B_STATUS_DOUWESEN_SPY)
	{
		return;
	}

	AddQuestRecord(B12B_HEADER, "13");
	B12B_SetStatus(B12B_STATUS_FRENCH_GOVERNOR);
	B11_HideNpc(B12_NPC_SPY);
}

bool B12B_SetSpyClean()
{
	ref pchar = GetMainCharacter();
	ref spy;
	float x, y, z;
	string locator;

	if (!IsEntity(loadedLocation) || !B11_HasNpc(B12_NPC_SPY))
	{
		return false;
	}
	if (loadedLocation.id != "Falaise_De_Fleur_townhall")
	{
		return false;
	}

	spy = characterFromID(B12_NPC_SPY);
	if (IsEntity(spy) && spy.location == loadedLocation.id)
	{
		return true;
	}

	if (!GetCharacterPos(pchar, &x, &y, &z))
	{
		return false;
	}
	locator = LAi_FindNearestFreeLocator("goto", x, y, z);
	if (locator == "")
	{
		return false;
	}

	B12_SetModel(spy, "soldier_fra6", "man");
	B12_SetDialogFile(B12_NPC_SPY, B12_DIALOG_FILE_SPY);
	B12_SetDialogNode(B12_NPC_SPY, "B1_2B_clean");
	LAi_SetStayTypeNoGroup(spy);
	if (ChangeCharacterAddressGroup(spy, loadedLocation.id, "goto", locator))
	{
		if (IsEntity(spy))
		{
			return true;
		}
	}
	B11_HideNpc(B12_NPC_SPY);
	return false;
}

void B12B_SpawnDouwesenWitnesses()
{
	if (B12B_GetStatus() != B12B_STATUS_DOUWESEN_INQUIRY && B12B_GetStatus() != B12B_STATUS_FRENCH_GOVERNOR)
	{
		B11_HideNpc(B12_NPC_WITNESS1);
		B11_HideNpc(B12_NPC_WITNESS2);
		B11_HideNpc(B12_NPC_WITNESS3);
		return;
	}

	B12_SetDialogFile(B12_NPC_WITNESS1, B12_DIALOG_FILE_WITNESS);
	B12_SetDialogFile(B12_NPC_WITNESS2, B12_DIALOG_FILE_WITNESS);
	B12_SetDialogFile(B12_NPC_WITNESS3, B12_DIALOG_FILE_WITNESS);
	B12_SetDialogNode(B12_NPC_WITNESS1, "First time");
	B12_SetDialogNode(B12_NPC_WITNESS2, "First time");
	B12_SetDialogNode(B12_NPC_WITNESS3, "First time");

	B11_PlaceNpc(B12_NPC_WITNESS1, "Douwesen_town", "goto");
	B11_PlaceNpc(B12_NPC_WITNESS2, "Douwesen_town", "goto");
	B11_PlaceNpc(B12_NPC_WITNESS3, "Douwesen_town", "goto");
	LAi_SetCitizenType(characterFromID(B12_NPC_WITNESS1));
	LAi_SetCitizenType(characterFromID(B12_NPC_WITNESS2));
	LAi_SetCitizenType(characterFromID(B12_NPC_WITNESS3));
}

void B12B_StartQuest()
{
	ref pchar = GetMainCharacter();

	if (B12B_IsStarted() || B12B_IsCompleted())
	{
		return;
	}

	B12B_ResetRuntime();
	B12B_SetStatus(B12B_STATUS_DOUWESEN_INQUIRY);
	pchar.quest_b1_status = "b1_2b_started";
	Log_SetStringToLog("PJ B1.2b: investigation started");
}

void B12B_RecordMalcolmHint()
{
	ref pchar = GetMainCharacter();

	if (CheckAttribute(pchar, "quest_b1_2b_malcolm_hint"))
	{
		return;
	}

	pchar.quest_b1_2b_malcolm_hint = true;
	AddQuestRecord(B12B_HEADER, "2");
	Log_SetStringToLog("PJ B1.2b: Malcolm hint taken");
}

bool B12B_CanMeetDouwesenSpy()
{
	string status = B12B_GetStatus();

	if (status == B12B_STATUS_DOUWESEN_INQUIRY)
	{
		return true;
	}
	return status == B12B_STATUS_DOUWESEN_SPY;
}

void B12B_RegisterWitness(string witnessId)
{
	int count;

	if (B12B_GetStatus() != B12B_STATUS_DOUWESEN_INQUIRY)
	{
		return;
	}

	if (!B12B_HasWitness(witnessId))
	{
		B12B_MarkWitness(witnessId);
		count = B12B_GetWitnessCount() + 1;
		B12B_SetWitnessCount(count);

		if (count == 1)
		{
			AddQuestRecord(B12B_HEADER, "1");
			B1_AddJournalRecord("11");
		}
	}

	B12B_SetStatus(B12B_STATUS_DOUWESEN_SPY);
}

bool B12B_CanDiscussFalaise()
{
	ref pchar = GetMainCharacter();
	aref questBook;

	if (B12B_GetStatus() != B12B_STATUS_FRENCH_GOVERNOR)
	{
		return false;
	}
	if (!CheckAttribute(pchar, "QuestInfo.PJ_B1_2B.Text"))
	{
		return false;
	}

	makearef(questBook, pchar.QuestInfo.PJ_B1_2B);
	return CheckQuestRecord(questBook, "13");
}

bool B12B_GovernorRedirect()
{
	if (!B12B_CanDiscussFalaise())
	{
		return false;
	}
	if (!B12B_SetSpyClean())
	{
		return false;
	}

	B12B_SetStatus(B12B_STATUS_FRENCH_SPY);
	AddQuestRecord(B12B_HEADER, "4");
	Log_SetStringToLog("PJ B1.2b: french governor redirected to spy");
	return true;
}

void B12B_StartFalaiseSpyDialog()
{
	ref spy;

	if (B12B_GetStatus() != B12B_STATUS_FRENCH_SPY)
	{
		return;
	}
	if (B12B_SetSpyClean())
	{
		spy = characterFromID(B12_NPC_SPY);
		DialogMain(spy);
	}
}

void B12B_SpyBriefingComplete()
{
	ref pchar = GetMainCharacter();

	if (B12B_GetStatus() != B12B_STATUS_FRENCH_SPY)
	{
		return;
	}

	pchar.quest_b1_2b_french_spy_met = true;
	B12B_SetStatus(B12B_STATUS_RETURN_SILEHARD);
	AddQuestRecord(B12B_HEADER, "5");
	Log_SetStringToLog("PJ B1.2b: spy delivered Isla Muelle lead");
}

void B12B_SilehardDestination()
{
	ref pchar = GetMainCharacter();

	if (B12B_GetStatus() != B12B_STATUS_RETURN_SILEHARD)
	{
		return;
	}

	pchar.quest_b1_2b_silehard_location_known = true;
	B12B_SetStatus(B12B_STATUS_NAVAL_ASSAULT);
	AddQuestRecord(B12B_HEADER, "6");
	B12B_OpenRitualRoute();
	B12B_PrepareNavalDefense();
	Log_SetStringToLog("PJ B1.2b: Silehard named shore and cave");
}

void B12B_StartNavalScene()
{
	if (B12B_GetStatus() != B12B_STATUS_NAVAL_ASSAULT || B12B_HasFleetDestroyed())
	{
		return;
	}

	B12B_PrepareNavalDefense();
	Log_SetStringToLog("Une fregate hollandaise protege les abords de la Cote eloignee.");
}

void B12B_StartNavalFight()
{
	B12B_StartNavalScene();
}

void B12B_FinishNavalFight()
{
	ref pchar = GetMainCharacter();

	if (B12B_HasFleetDestroyed())
	{
		return;
	}
	if (!B12B_AreNavalCaptainsDead())
	{
		return;
	}

	pchar.quest_b1_2b_fleet_destroyed = true;
	DeleteAttribute(pchar, "quest_b1_2b_naval_prepared");
	B12B_SetStatus(B12B_STATUS_RITUAL_CAVE);
	AddQuestRecord(B12B_HEADER, "8");
	B12B_CleanupNavalDefense();
	B12B_OpenRitualRoute();
	Log_SetStringToLog("PJ B1.2b: bay defense destroyed");
}

int B12B_GetRitualPriestIndex()
{
	int index = GetCharacterIndex(B12B_NPC_RITUAL_PRIEST);
	ref priest;

	if (index >= 0)
	{
		return index;
	}
	index = B12B_FindFreeQuestCharacterSlot();
	if (index < 0)
	{
		Trace("PJ B1.2b: no free slot for the ritual priest");
		return -1;
	}

	priest = GetCharacter(index);
	priest.id = B12B_NPC_RITUAL_PRIEST;
	priest.name = "Prêtre de Shango";
	priest.lastname = "";
	priest.sound_type = "priest";
	priest.nation = HOLLAND;
	priest.skill.Defence = 7;
	LAi_NoRebirthEnable(priest);
	LAi_SetLoginTime(priest, 0.0, 24.0);
	LAi_SetHP(priest, 100.0, 100.0);
	return index;
}

string B12B_FindRitualLocator(string preferredLocator)
{
	ref pchar = GetMainCharacter();
	aref point;
	float x, y, z;

	if (CheckAttribute(loadedLocation, "locators.goto." + preferredLocator))
	{
		makearef(point, loadedLocation.locators.goto.(preferredLocator));
		x = stf(point.x);
		y = stf(point.y);
		z = stf(point.z);
		if (CheckLocationPosition(loadedLocation, x, y, z))
		{
			return preferredLocator;
		}
		return LAi_FindNearestFreeLocator("goto", x, y, z);
	}
	if (GetCharacterPos(pchar, &x, &y, &z))
	{
		return LAi_FindNearestFreeLocator("goto", x, y, z);
	}
	return "";
}

void B12B_EquipRitualWeapon(ref npc, string itemId)
{
	if (!CheckCharacterItem(npc, itemId))
	{
		GiveItem2Character(npc, itemId);
	}
	EquipCharacterByItem(npc, itemId);
}

void B12B_ConfigureRitualCombatant(ref npc)
{
	npc.skill.Sneak = 10;

	if (npc.id == B12B_NPC_RITUAL_PRIEST)
	{
		npc.rank = 75;
		npc.skill.Leadership = 10;
		npc.skill.Fencing = 3;
		B12B_EquipRitualWeapon(npc, "blade5");
		if (CheckAttribute(npc, "equip.gun"))
		{
			RemoveCharacterEquip(npc, GUN_ITEM_TYPE);
		}
		return;
	}

	npc.rank = 50;
	npc.skill.Leadership = 2;
	npc.skill.Fencing = 10;
	if (npc.id == B12_NPC_GUARD_CHIEF)
	{
		npc.skill.Leadership = 9;
	}
	B12B_EquipRitualWeapon(npc, "blade19");
	B12B_EquipRitualWeapon(npc, "pistol3");
}

bool B12B_PlaceRitualCombatant(string npcId, string model, string preferredLocator)
{
	ref npc;
	string locator;

	if (!B11_HasNpc(npcId))
	{
		return false;
	}
	npc = characterFromID(npcId);
	B12B_ConfigureRitualCombatant(npc);
	if (!IsEntity(npc))
	{
		locator = B12B_FindRitualLocator(preferredLocator);
		if (locator == "")
		{
			return false;
		}
		B12_SetModel(npc, model, "man");
		if (!ChangeCharacterAddressGroup(npc, "Muelle_ANIMISTS", "goto", locator))
		{
			return false;
		}
		if (!IsEntity(npc))
		{
			B11_HideNpc(npcId);
			return false;
		}
	}
	LAi_SetStayTypeNoGroup(npc);
	LAi_SetImmortal(npc, true);
	LAi_group_MoveCharacter(npc, B12B_GROUP_PRIESTS);
	return true;
}

bool B12B_PreparePriests()
{
	if (B12B_GetRitualPriestIndex() < 0)
	{
		return false;
	}
	if (!B12B_PlaceRitualCombatant(B12_NPC_GUARD_CHIEF, "offic_hol", "goto37"))
	{
		return false;
	}
	if (!B12B_PlaceRitualCombatant(B12B_NPC_RITUAL_PRIEST, "ANIMISTS1", "goto28"))
	{
		return false;
	}
	if (!B12B_PlaceRitualCombatant(B12_NPC_GUARD1, "soldier_hol2", "goto11"))
	{
		return false;
	}
	if (!B12B_PlaceRitualCombatant(B12_NPC_GUARD2, "soldier_hol3", "goto12"))
	{
		return false;
	}

	B12_SetDialogFile(B12_NPC_GUARD_CHIEF, B12_DIALOG_FILE_PRIEST_CHIEF);
	B12_SetDialogNode(B12_NPC_GUARD_CHIEF, "B1_2B_priest_chief");
	return true;
}

void B12B_ResumeRitualCombatant(string npcId)
{
	ref npc;

	if (!B11_HasNpc(npcId))
	{
		return;
	}
	npc = characterFromID(npcId);
	if (LAi_IsDead(npc))
	{
		return;
	}
	B12B_ConfigureRitualCombatant(npc);
	LAi_SetWarriorTypeNoGroup(npc);
	LAi_SetImmortal(npc, false);
	LAi_group_MoveCharacter(npc, B12B_GROUP_PRIESTS);
}

void B12B_ResumeRitualFight()
{
	B12B_ResumeRitualCombatant(B12_NPC_GUARD_CHIEF);
	B12B_ResumeRitualCombatant(B12_NPC_GUARD1);
	B12B_ResumeRitualCombatant(B12_NPC_GUARD2);
	B12B_ResumeRitualCombatant(B12B_NPC_RITUAL_PRIEST);
	LAi_group_FightGroups(B12B_GROUP_PRIESTS, LAI_GROUP_PLAYER, true);
}

void B12B_StartRitualScene()
{
	ref pchar = GetMainCharacter();
	ref chief;

	if (CheckAttribute(pchar, "quest_b1_2b_ritual_fight_started"))
	{
		B12B_ResumeRitualFight();
		return;
	}
	if (!B12B_PreparePriests())
	{
		return;
	}

	AddQuestRecord(B12B_HEADER, "9");
	chief = characterFromID(B12_NPC_GUARD_CHIEF);
	LAi_SetActorTypeNoGroup(chief);
	LAi_ActorDialog(chief, pchar, "", 12.0, 0);
}

void B12B_StartPriestFight()
{
	ref pchar = GetMainCharacter();

	if (B12B_GetStatus() != B12B_STATUS_RITUAL_CAVE)
	{
		return;
	}
	if (CheckAttribute(pchar, "quest_b1_2b_ritual_fight_started"))
	{
		return;
	}

	pchar.quest_b1_2b_ritual_fight_started = true;
	pchar.quest.PJ_B1_2B_RITUAL_COMBAT.win_condition.l1 = "NPC_Death";
	pchar.quest.PJ_B1_2B_RITUAL_COMBAT.win_condition.l1.character = B12_NPC_GUARD_CHIEF;
	pchar.quest.PJ_B1_2B_RITUAL_COMBAT.win_condition.l2 = "NPC_Death";
	pchar.quest.PJ_B1_2B_RITUAL_COMBAT.win_condition.l2.character = B12_NPC_GUARD1;
	pchar.quest.PJ_B1_2B_RITUAL_COMBAT.win_condition.l3 = "NPC_Death";
	pchar.quest.PJ_B1_2B_RITUAL_COMBAT.win_condition.l3.character = B12_NPC_GUARD2;
	pchar.quest.PJ_B1_2B_RITUAL_COMBAT.win_condition.l4 = "NPC_Death";
	pchar.quest.PJ_B1_2B_RITUAL_COMBAT.win_condition.l4.character = B12B_NPC_RITUAL_PRIEST;
	pchar.quest.PJ_B1_2B_RITUAL_COMBAT.win_condition = B12B_EVENT_PRIESTS_DONE;
	B12B_ResumeRitualFight();
}

void B12B_FinishPriestFight()
{
	ref pchar = GetMainCharacter();

	if (B12B_GetStatus() != B12B_STATUS_RITUAL_CAVE)
	{
		return;
	}

	pchar.quest_b1_2b_priests_dead = true;
	B12B_SetStatus(B12B_STATUS_PRIESTS_DEAD);
	AddQuestRecord(B12B_HEADER, "10");
	Log_SetStringToLog("La lettre de cachet et le cadeau diplomatique sont introuvables.");
}

void B12B_FinalReport()
{
	ref pchar = GetMainCharacter();

	AddQuestRecord(B12B_HEADER, "11");
	AddQuestRecord(B12B_HEADER, "12");
	CloseQuestHeader(B12B_HEADER);
	B12B_SetStatus(B12B_STATUS_CLOSED);
	pchar.quest_b1_status = "b1_2b_completed";
	pchar.quest_b1_2b_war_timer_started = true;
	B12B_CleanupNavalDefense();
	B12B_ResetFakeGuardPresentation();
	B12_HideCoreB12Npcs();
	B11_HideNpc(B12_NPC_SPY);
	B12B_OpenRitualRoute();
	pchar.quest.PJ_B1_2B_WAR_TIMER.win_condition.l1 = "Timer";
	pchar.quest.PJ_B1_2B_WAR_TIMER.win_condition.l1.date.day = GetAddingDataDay(0, 0, 14);
	pchar.quest.PJ_B1_2B_WAR_TIMER.win_condition.l1.date.month = GetAddingDataMonth(0, 0, 14);
	pchar.quest.PJ_B1_2B_WAR_TIMER.win_condition.l1.date.year = GetAddingDataYear(0, 0, 14);
	pchar.quest.PJ_B1_2B_WAR_TIMER.win_condition = B12B_EVENT_WAR_TIMER_READY;
	Log_SetStringToLog("PJ B1.2b: war timer started");
}

void B12B_WarTimerReady()
{
	ref pchar = GetMainCharacter();

	pchar.quest_b1_3_available = "yes";
	pchar.quest_b1_status = "b1_3_available";
	Log_SetStringToLog("PJ B1.3 available");
}

void B1_2B_UpdateQuestTracker()
{
	ref pchar = GetMainCharacter();
	string status = B12B_GetStatus();

	B12B_SyncTransverseState();

	if (!B12B_IsStarted() || B12B_IsCompleted())
	{
		return;
	}
	if (B1_IsAnotherSubquestActive(B12B_TRANS_SUBQUEST))
	{
		return;
	}

	pchar.quest_in_progress = B12B_HEADER;
	pchar.quest_in_progress_step = status;
}

void B1_2B_EnforceState()
{
	bool spyClean = false;
	string status = B12B_GetStatus();

	B12B_SyncTransverseState();

	if (!B12B_IsStarted() || B12B_IsCompleted())
	{
		return;
	}

	B12B_OpenRitualRoute();

	switch (status)
	{
		case B12B_STATUS_FRENCH_SPY:
			spyClean = true;
		break;

		case B12B_STATUS_RETURN_SILEHARD:
			spyClean = true;
		break;

		case B12B_STATUS_NAVAL_ASSAULT:
			spyClean = true;
		break;

		case B12B_STATUS_RITUAL_CAVE:
			spyClean = true;
		break;

		case B12B_STATUS_PRIESTS_DEAD:
			spyClean = true;
		break;
	}

	if (spyClean)
	{
		B12B_SpawnDouwesenWitnesses();
	}
	if (status == B12B_STATUS_FRENCH_SPY)
	{
		B12B_SetSpyClean();
	}

	if (B12B_GetStatus() == B12B_STATUS_NAVAL_ASSAULT && !B12B_HasFleetDestroyed())
	{
		B12B_PrepareNavalDefense();
	}
}

void B1_2B_ProcessLocationEnter()
{
	string status = B12B_GetStatus();

	if (!B12B_CanReachRitual() || !IsEntity(loadedLocation))
	{
		return;
	}

	switch (loadedLocation.id)
	{
		case "Muelle_shore_02":
			B12B_OpenRitualRoute();
		break;

		case "Muelle_Cave":
			B12B_OpenRitualRoute();
		break;

		case "Muelle_ANIMISTS":
			switch (status)
			{
				case B12B_STATUS_NAVAL_ASSAULT:
					B12B_SetStatus(B12B_STATUS_RITUAL_CAVE);
					B12B_StartRitualScene();
				break;

				case B12B_STATUS_RITUAL_CAVE:
					B12B_StartRitualScene();
				break;
			}
		break;
	}
}

bool QuestComplete_B1_2B(string sQuestName)
{
	B12B_SyncTransverseState();

	if (
		sQuestName != B12B_EVENT_MALCOLM_HINT &&
		sQuestName != B12B_EVENT_WITNESS1 &&
		sQuestName != B12B_EVENT_WITNESS2 &&
		sQuestName != B12B_EVENT_WITNESS3 &&
		sQuestName != B12B_EVENT_FRENCH_GOVERNOR &&
		sQuestName != B12B_EVENT_FRENCH_SPY &&
		sQuestName != B12B_EVENT_SILEHARD_DESTINATION &&
		sQuestName != B12B_EVENT_NAVAL_SCENE &&
		sQuestName != B12B_EVENT_NAVAL_FIGHT &&
		sQuestName != B12B_EVENT_NAVAL_DONE &&
		sQuestName != B12B_EVENT_RITUAL_SCENE &&
		sQuestName != B12B_EVENT_PRIEST_FIGHT &&
		sQuestName != B12B_EVENT_PRIESTS_DONE &&
		sQuestName != B12B_EVENT_FINAL_REPORT &&
		sQuestName != B12B_EVENT_WAR_TIMER_READY &&
		B1_IsAnotherSubquestActive(B12B_TRANS_SUBQUEST)
	)
	{
		return false;
	}

	switch (sQuestName)
	{
		case B12B_EVENT_MALCOLM_HINT:
			B12B_RecordMalcolmHint();
			return true;
		break;

		case B12B_EVENT_WITNESS1:
			B12B_RegisterWitness(B12_NPC_WITNESS1);
			return true;
		break;

		case B12B_EVENT_WITNESS2:
			B12B_RegisterWitness(B12_NPC_WITNESS2);
			return true;
		break;

		case B12B_EVENT_WITNESS3:
			B12B_RegisterWitness(B12_NPC_WITNESS3);
			return true;
		break;

		case B12B_EVENT_FRENCH_GOVERNOR:
			B12B_GovernorRedirect();
			return true;
		break;

		case B12B_EVENT_FRENCH_SPY:
			B12B_SpyBriefingComplete();
			return true;
		break;

		case B12B_EVENT_SILEHARD_DESTINATION:
			B12B_SilehardDestination();
			return true;
		break;

		case B12B_EVENT_NAVAL_SCENE:
			B12B_StartNavalScene();
			return true;
		break;

		case B12B_EVENT_NAVAL_FIGHT:
			B12B_StartNavalFight();
			return true;
		break;

		case B12B_EVENT_NAVAL_DONE:
			B12B_FinishNavalFight();
			return true;
		break;

		case B12B_EVENT_RITUAL_SCENE:
			B12B_StartRitualScene();
			return true;
		break;

		case B12B_EVENT_PRIEST_FIGHT:
			B12B_StartPriestFight();
			return true;
		break;

		case B12B_EVENT_PRIESTS_DONE:
			B12B_FinishPriestFight();
			return true;
		break;

		case B12B_EVENT_FINAL_REPORT:
			B12B_FinalReport();
			return true;
		break;

		case B12B_EVENT_WAR_TIMER_READY:
			B12B_WarTimerReady();
			return true;
		break;
	}

	return false;
}
