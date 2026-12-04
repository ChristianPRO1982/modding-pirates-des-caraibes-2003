//nclude "DIALOGS\PJ Quest B1_2 DutchFakeEnglishGuardChief_dialog.h"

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
		Dialog.CurrentNode = "B1_2A_theft";
	}

	switch(Dialog.CurrentNode)
	{
		case "B1_2A_theft":
			Trace("PJ B1.2a Redmond: chief dialogue opened");
			d.Text = DLG_TEXT[0];
			Link.l1 = DLG_TEXT[1];
			Link.l1.go = "B1_2A_theft_2";
			Diag.TempNode = "B1_2A_theft";
		break;

		case "B1_2A_theft_2":
			d.Text = DLG_TEXT[2];
			Link.l1 = DLG_TEXT[3];
			Link.l1.go = "B1_2A_theft_3";
		break;

		case "B1_2A_theft_3":
			d.Text = DLG_TEXT[4];
			Link.l1 = DLG_TEXT[5];
			Link.l1.go = "B1_2A_theft_complete";
		break;

		case "B1_2A_theft_complete":
			QuestComplete_B1_2A("PJ_B1_2A_THEFT_COMPLETE");
			d.Text = DLG_TEXT[6];
			Link.l1 = DLG_TEXT[7];
			Link.l1.go = "exit";
		break;

		case "exit":
			Diag.CurrentNode = Diag.TempNode;
			DialogExit();
		break;
	}
}
