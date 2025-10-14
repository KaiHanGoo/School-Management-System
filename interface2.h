#pragma once
#include <stdlib.h>
#include <windows.h>
using namespace std;

void display_menu(){
    system("Color b4"); //light cyan bg,red text
    cout << "-------------------------------------------------------------\n";
    usleep(50000);
    cout << "|\t\t          WELCOME TO \t\t\t    |\n";
    usleep(50000);
    cout << "|                _____       _   _       ____   \t    |" << endl;
    usleep(50000);
    cout << "|               / ___ \\     | | / /     / __ \\  \t    |" << endl;
    usleep(50000);
    cout << "|              / /   \\_|    | |/ /     / /  \\_\\ \t    |" << endl;
    usleep(50000);
    cout << "|              | |   __     |   /      \\ \\____   \t    |      " << endl;
    usleep(50000);
    cout << "|              | |  |_ |    |   \\       \\____ \\ \t    |" << endl;
    usleep(50000);
    cout << "|              \\ \\___| |    | |\\ \\      ____/ | \t    |      " << endl;
    usleep(50000);
    cout << "|               \\______|    |_| \\_\\     \\_____/  \t    |     " << endl;
    usleep(50000);
    cout <<"================== School Management System ================="<<endl;
    usleep(50000);
    cout << "|                                                           |\n";
    usleep(50000);
    cout << "| \t         Only SCHOOL ADMIN can access \t            |\n";
    usleep(50000);
    cout << "|   Please enter the password to log in to this system ^-^  |\n";
    usleep(50000);
    cout << "|                                                           |\n";
    usleep(50000);
    cout << "-------------------------------------------------------------\n";
}

void gks(){
    cout << "============================================================= "<< endl;
    usleep(50000);
    cout << "|                _____       _   _       ____   \t    |" << endl;
    usleep(50000);
    cout << "|               / ___ \\     | | / /     / __ \\  \t    |" << endl;
    usleep(50000);
    cout << "|              / /   \\_|    | |/ /     / /  \\_\\ \t    |" << endl;
    usleep(50000);
    cout << "|              | |   __     |   /      \\ \\____   \t    |      " << endl;
    usleep(50000);
    cout << "|              | |  |_ |    |   \\       \\____ \\ \t    |" << endl;
    usleep(50000);
    cout << "|              \\ \\___| |    | |\\ \\      ____/ | \t    |      " << endl;
    usleep(50000);
    cout << "|               \\______|    |_| \\_\\     \\_____/  \t    |     " << endl;
    usleep(50000);
    cout <<"================== School Management System ================="<<endl;
    usleep(50000);

}



void display_mainmenu(){
    system("Color 5E"); //magenta bg,yellow text
    gks();
    cout<<"|           STUDENT           |           TEACHER           |"<<endl;
        usleep(50000);
    cout<<"|===========================================================|"<<endl;
        usleep(50000);
	cout<<"|1)   Add Student Records     |10)   Add Teacher Records    |"<<endl;
	    usleep(50000);
    cout<<"|2)   Add Student Results     |11)   View Teacher Records   |"<<endl;
        usleep(50000);
	cout<<"|3)   View Student Records    |12)   View Sorted Records    |"<<endl;
	    usleep(50000);
    cout<<"|4)   View Sorted Records     |13)   View Latest Records    |"<<endl;
	    usleep(50000);
    cout<<"|5)   View Latest Records     |14)   Search Teacher Records |"<<endl;
	    usleep(50000);
    cout<<"|6)   View Student Results    |15)   Edit Teacher Records   |"<<endl;
        usleep(50000);
    cout<<"|7)   Search Student Records  |16)   Delete Teacher Records |"<<endl;
	    usleep(50000);
    cout<<"|8)   Edit Student Records    |                             |"<<endl;
	    usleep(50000);
	cout<<"|9)   Delete Student Records  |                             |"<<endl;
	    usleep(50000);
    cout<<"|===========================================================|"<<endl;
        usleep(50000);
	cout<<"|                     Click [0] to Exit                     |"<<endl;
	    usleep(50000);
	cout<<"============================================================="<<endl<<endl;
}

/*void searching(){
    cout<< "\t\t\t           ___   ____     _      ___    ____       "<< endl;
    cout<< "\t\t\t          /   \\ |        / \\    |   \\  /     |    |    "<< endl;
    cout<< "\t\t\t          \\___  |____   /___\\   |___/  |     |____|      "<< endl;
    cout<< "\t\t\t              \\ |      /     \\  |\\     |     |    |   "<< endl;
    cout<< "\t\t\t          \\___/ |____ /       \\ | \\    \\____ |    |    "<< endl;
}*/

void as(){
    system("color 3e"); //cyan bg,black text
    cout<< "   _    __   __     __  ___       __   __      ___     "<< endl;
    usleep(50000);
    cout<< "  /_\\  |  \\ |  \\   |__   |  |  | |  \\ |__ |\\ |  |           "<< endl;
    usleep(50000);
    cout<< " /   \\ |__/ |__/    __|  |  |__| |__/ |__ | \\|  |          "<< endl;
    usleep(50000);
    cout<< endl;
}

void atc(){
    system("color 3e"); //cyan bg,black text
    cout<< "   _    __   __    ___  __   _    __       __  __                     "<< endl;
    usleep(50000);
    cout<< "  /_\\  |  \\ |  \\    |  |__  /_\\  |   |__| |__ |__|                           "<< endl;
    usleep(50000);
    cout<< " /   \\ |__/ |__/    |  |__ /   \\ |__ |  | |__ |\\                        "<< endl;
    usleep(50000);
    cout<< endl;
}

void vs(){
    system("color 3e"); //cyan bg,black text
    cout<< "          __            __  ___       __   __      ___         "<< endl;
    usleep(50000);
    cout<< " \\   / | |__  |    |   |__   |  |  | |  \\ |__ |\\ |  |                 "<< endl;
    usleep(50000);
    cout<< "  \\_/  | |__  |_/\\_|    __|  |  |__| |__/ |__ | \\|  |           "<< endl;
    usleep(50000);
    cout<< endl;
}

void vtc(){
    system("color 3e"); //cyan bg,black text
    cout<< "          __           ___  __   _    __       __  __       "<< endl;
    usleep(50000);
    cout<< " \\   / | |__  |    |    |  |__  /_\\  |   |__| |__ |__|            "<< endl;
    usleep(50000);
    cout<< "  \\_/  | |__  |_/\\_|    |  |__ /   \\ |__ |  | |__ |\\                     "<< endl;
    usleep(50000);
    cout<< endl;
}

void ds(){
    system("color 3e"); //cyan bg,black text
    cout<< "  __   __      __ ___  __    __  ___       __   __      ___    "<< endl;
    usleep(50000);
    cout<< " |  \\ |__ |   |__  |  |__   |__   |  |  | |  \\ |__ |\\ |  |        "<< endl;
    usleep(50000);
    cout<< " |__/ |__ |__ |__  |  |__    __|  |  |__| |__/ |__ | \\|  |            "<< endl;
    usleep(50000);
    cout<< endl;
}

void dtc(){
    system("color 3e"); //cyan bg,black text
    cout<< "  __   __      __ ___  __   ___  __   _    __       __  __   "<< endl;
    usleep(50000);
    cout<< " |  \\ |__ |   |__  |  |__    |  |__  /_\\  |   |__| |__ |__|  "<< endl;
    usleep(50000);
    cout<< " |__/ |__ |__ |__  |  |__    |  |__ /   \\ |__ |  | |__ |\\    "<< endl;
    usleep(50000);
    cout<< endl;
}

void scs(){
    system("color 3e"); //cyan bg,black text
    cout<< "  __   __   _    __   __         __  ___       __   __      ___       "<< endl;
    usleep(50000);
    cout<< " |__  |__  /_\\  |__| |    |__|  |__   |  |  | |  \\ |__ |\\ |  |        "<< endl;
    usleep(50000);
    cout<< "  __| |__ /   \\ |\\   |__  |  |   __|  |  |__| |__/ |__ | \\|  |      "<< endl;
    usleep(50000);
    cout<< endl;
}

void stc(){
    system("color 3e"); //cyan bg,black text
    cout<< "  __   __   _    __   __         ___  __    _    __       __  __    "<< endl;
    usleep(50000);
    cout<< " |__  |__  /_\\  |__| |    |__|    |  |__   /_\\  |   |__| |__ |__|    "<< endl;
    usleep(50000);
    cout<< "  __| |__ /   \\ |\\   |__  |  |    |  |__  /   \\ |__ |  | |__ |\\    "<< endl;
    usleep(50000);
    cout<< endl;
}

void es(){
    system("color 3e"); //cyan bg,black text
    cout<< "  __  __    ___   __  ___       __   __      ___               "<< endl;
    usleep(50000);
    cout<< " |__ |  \\ |  |   |__   |  |  | |  \\ |__ |\\ |  |                    "<< endl;
    usleep(50000);
    cout<< " |__ |__/ |  |    __|  |  |__| |__/ |__ | \\|  |                    "<< endl;
    usleep(50000);
    cout<< endl;
}

void etc(){
    system("color 3e"); //cyan bg,black text
    cout<< "  __  __    ___   ___  __   _    __       __  __      "<< endl;
    usleep(50000);
    cout<< " |__ |  \\ |  |     |  |__  /_\\  |   |__| |__ |__|      "<< endl;
    usleep(50000);
    cout<< " |__ |__/ |  |     |  |__ /   \\ |__ |  | |__ |\\      "<< endl;
    usleep(50000);
    cout<< endl;
}

void ss(){
    system("color 3e"); //cyan bg,black text
    cout<< "  __   __   __  ___   __  ___       __   __      ___       "<< endl;
    usleep(50000);
    cout<< " |__  |  | |__|  |   |__   |  |  | |  \\ |__ |\\ |  |     "<< endl;
    usleep(50000);
    cout<< "  __| |__| |\\    |    __|  |  |__| |__/ |__ | \\|  |        "<< endl;
    usleep(50000);
    cout<< endl;
}

void sotc(){
    system("color 3e"); //cyan bg,black text
    cout<< "  __   __   __  ___   ___  __   _    __       __  __    "<< endl;
    usleep(50000);
    cout<< " |__  |  | |__|  |     |  |__  /_\\  |   |__| |__ |__|    "<< endl;
    usleep(50000);
    cout<< "  __| |__| |\\    |     |  |__ /   \\ |__ |  | |__ |\\     "<< endl;
    usleep(50000);
    cout<< endl;
}

void ir(){
    system("color 3e"); //cyan bg,black text
    cout<< "         __       ___    __   __  __           ___          "<< endl;
    usleep(50000);
    cout<< " | |\\ | |__| |  |  |    |__| |__ |__  |  | |    |        "<< endl;
    usleep(50000);
    cout<< " | | \\| |    |__|  |    |\\   |__  __| |__| |__  |           "<< endl;
    usleep(50000);
    cout<< endl;
}

void vr(){
    system("color 3e"); //cyan bg,black text
    cout<< "           __            __   __  __           ___          "<< endl;
    usleep(50000);
    cout<< " \\   /  | |__ |  _  |   |__| |__ |__  |  | |    |        "<< endl;
    usleep(50000);
    cout<< "  \\_/   | |__ |_| |_|   |\\   |__  __| |__| |__  |           "<< endl;
    usleep(50000);
    cout<< endl;
}

void ex(){
    system("color 3e"); //cyan bg,black text
    cout<< "  __      ___             "<< endl;
    usleep(50000);
    cout<< " |__ \\/ |  |            "<< endl;
    usleep(50000);
    cout<< " |__ /\\ |  |            "<< endl;
    usleep(50000);
    cout<< endl;
}


