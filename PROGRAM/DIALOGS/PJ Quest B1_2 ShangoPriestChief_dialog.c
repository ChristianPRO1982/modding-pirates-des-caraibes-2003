//nclude "DIALOGS\PJ Quest B1_2 ShangoPriestChief_dialog.h"

void ProcessDialogEvent()
{
	ref NPChar, PChar, d;
	aref Link, Diag;

	PChar = GetMainCharacter();

	DeleteAttribute(&Dialog, "Links");

	makeref(NPChar, CharacterRef);
	makearef(Link, Dialog.Links);
	makeref(d, Dialog);
	makearef(Diag, NPChar.Dialog);

	if (Dialog.CurrentNode == "First time")
	{
		Dialog.CurrentNode = "B1_2B_priest_chief";
	}

	switch(Dialog.CurrentNode)
	{
		case "B1_2B_priest_chief":
			d.Text = DLG_TEXT[0];
			Link.l1 = DLG_TEXT[1];
			Link.l1.go = "B1_2B_priest_chief_2";
		break;

		case "B1_2B_priest_chief_2":
			d.Text = DLG_TEXT[2];
			Link.l1 = DLG_TEXT[3];
			Link.l1.go = "B1_2B_priest_chief_fight";
		break;

		case "B1_2B_priest_chief_fight":
			Diag.CurrentNode = Diag.TempNode;
			AddDialogExitQuest("PJ_B1_2B_PRIEST_FIGHT");
			DialogExit();
		break;
	}
}
