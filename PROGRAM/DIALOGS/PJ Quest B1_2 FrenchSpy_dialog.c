//nclude "DIALOGS\PJ Quest B1_2 FrenchSpy_dialog.h"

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

	switch(Dialog.CurrentNode)
	{
		case "First time":
			if (B12B_GetStatus() == B12B_STATUS_FRENCH_SPY)
			{
				Dialog.CurrentNode = "B1_2B_clean";
			}
			else
			{
				Dialog.CurrentNode = "B1_2B_ragged";
			}
		break;

		case "B1_2B_ragged":
			d.Text = "Les haillons me servent mieux que les salons, capitaine. Si vous cherchez des certitudes, allez parler a ceux qui portent une couronne.";
			Link.l1 = "Je vois. Vous preferez garder vos verites pour plus tard.";
			Link.l1.go = "exit";
			Diag.TempNode = "B1_2B_ragged";
		break;

		case "B1_2B_ragged_briefing":
			d.Text = DLG_TEXT[0];
			Link.l1 = DLG_TEXT[1];
			Link.l1.go = "B1_2B_ragged_motive";
		break;

		case "B1_2B_ragged_motive":
			d.Text = DLG_TEXT[2];
			Link.l1 = DLG_TEXT[3];
			Link.l1.go = "B1_2B_ragged_rendezvous";
		break;

		case "B1_2B_ragged_rendezvous":
			d.Text = DLG_TEXT[4];
			Link.l1 = DLG_TEXT[5];
			Link.l1.go = "B1_2B_ragged_briefing_exit";
		break;

		case "B1_2B_ragged_briefing_exit":
			Diag.CurrentNode = Diag.TempNode;
			AddDialogExitQuest("PJ_B1_2B_DOUWESEN_SPY_FINISH");
			DialogExit();
		break;

		case "B1_2B_clean":
			d.Text = DLG_TEXT[6];
			Link.l1 = DLG_TEXT[7];
			Link.l1.go = "B1_2B_clean_2";
		break;

		case "B1_2B_clean_2":
			d.Text = DLG_TEXT[8];
			Link.l1 = DLG_TEXT[9];
			Link.l1.go = "B1_2B_clean_3";
		break;

		case "B1_2B_clean_3":
			d.Text = DLG_TEXT[10];
			Link.l1 = DLG_TEXT[11];
			Link.l1.go = "B1_2B_clean_done";
		break;

		case "B1_2B_clean_done":
			QuestComplete_B1_2B("PJ_B1_2B_FRENCH_SPY");
			Diag.TempNode = "B1_2B_clean_repeat";
			Diag.CurrentNode = Diag.TempNode;
			DialogExit();
		break;

		case "B1_2B_clean_repeat":
			d.Text = DLG_TEXT[12];
			Link.l1 = DLG_TEXT[13];
			Link.l1.go = "exit";
		break;

		case "exit":
			Diag.CurrentNode = Diag.TempNode;
			DialogExit();
		break;
	}
}
