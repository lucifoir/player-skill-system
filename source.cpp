#include "header.h"

sAdr skillAlloc(sList SL){
  Skill input;

  cin.ignore (std::numeric_limits<std::streamsize>::max(), '\n');

  cout << "\n\t\t\t\t\t\t\t\t\tInput Skill Data\n"; 
  cout << "\t\t\t\t\t\t\t\t\tName             : "; 
  getline(cin, input.name);

  if(findSkill(SL, input.name)){

    cout << 
    "\n\n\t\t\t\t\t\t\t\t\t\e[3m\033[1;33mthere's already a skill with that name!\e[0m\n";

    return nullptr;
  }
  else
  {

    cout << "\t\t\t\t\t\t\t\t\tType             : "; 
    getline(cin, input.type);
    cout << "\t\t\t\t\t\t\t\t\tDescription      : "; 
    getline(cin, input.desc);
    cout << "\t\t\t\t\t\t\t\t\tDamage           : "; 
    cin >> input.damage;
    cout << "\t\t\t\t\t\t\t\t\tMana Consumption : "; 
    cin >> input.mp_cons; 
    cout << "\t\t\t\t\t\t\t\t\tInput Requirement\n";
    cout << "\t\t\t\t\t\t\t\t\tMinimum Level        : "; 
    cin >> input.req.level;
    cout << "\t\t\t\t\t\t\t\t\tMinimum Intelligence : "; 
    cin >> input.req.intel;
    cout << "\t\t\t\t\t\t\t\t\tMinimum Mana         : "; 
    cin >> input.req.mp; cout << endl;

    sAdr S = new sNode;
    S->skill = input;

    return S;
  }
}
pAdr playerAlloc(pList PL){
  Player input;

  cin.ignore (std::numeric_limits<std::streamsize>::max(), '\n');

  cout << "\n\t\t\t\t\t\t\t\t\tInput Player Data\n";
  cout << "\t\t\t\t\t\t\t\t\tID          : "; 
  getline(cin, input.id);

  if(findPlayer(PL, input.id)){

    cout << 
    "\n\n\t\t\t\t\t\t\t\t\t\e[3m\033[1;33mthere's already a player with that ID!\e[0m\n";

    return nullptr;
  }
  else
  {

    cout << "\t\t\t\t\t\t\t\t\tName        : "; 
    getline(cin, input.name);
    cout << "\t\t\t\t\t\t\t\t\tLevel       : "; 
    cin >> input.level;

    cin.ignore (std::numeric_limits<std::streamsize>::max(), '\n');

    cout << "\t\t\t\t\t\t\t\t\tInput Status\n";
    cout << "\t\t\t\t\t\t\t\t\tHP           : "; 
    cin >> input.stats.hp;
    cout << "\t\t\t\t\t\t\t\t\tMP           : "; 
    cin >> input.stats.mp;
    cout << "\t\t\t\t\t\t\t\t\tStrength     : "; 
    cin >> input.stats.strength;
    cout << "\t\t\t\t\t\t\t\t\tAgility      : "; 
    cin >> input.stats.agility;
    cout << "\t\t\t\t\t\t\t\t\tIntelligence : "; 
    cin >> input.stats.intel;
    cout << "\t\t\t\t\t\t\t\t\tStamina      : "; 
    cin >> input.stats.stamina; cout << endl;

    pAdr P = new pNode;
    P->player = input;

    return P;
  }
}
void insertSkill(sList& SL, sAdr S){
  if(!S)return;
  else
  {

    if(!SL.head){

      SL.head = S; SL.tail = S;

      SL.n++;

      cout << 
      "\n\n\t\t\t\t\t\t\t\t\t\e[3m\033[1;32mSkill inserted successfully\e[0m\n";
    } 
    else 
    {

      SL.tail->next = S; 
      S->prev = SL.tail;
      SL.tail = S;

      SL.n++;

      cout << 
      "\n\n\t\t\t\t\t\t\t\t\t\e[3m\033[1;32mSkill inserted successfully\e[0m\n";
    }
  }
}
void insertPlayer(pList& PL, pAdr P){
  if(!P)return;
  else
  {
      if(!PL.head){

      PL.head = P; PL.tail = P;

      PL.n++;

      cout << 
      "\n\t\t\t\t\t\t\t\t\t\e[3m\033[1;32mPlayer inserted successfully\e[0m\n";
    } 
    else
    {

      PL.tail->next = P; 
      P->prev = PL.tail;
      PL.tail = P;

      PL.n++;

      cout << 
      "\n\n\t\t\t\t\t\t\t\t\t\e[3m\033[1;32mPlayer inserted successfully\e[0m\n";
    }
  }
}

void selectSkill(pList& PL, sList& SL){
  string id; bool flag = true; string name;
  pAdr P = nullptr; sAdr S = nullptr;

  showPlayer(PL);

  cout  << "\t\t\t\t\t\t\t\t\tSelect Player\n" 
        << "\t\t\t\t\t\t\t\t\tInput player ID : "; 
  cin.ignore (std::numeric_limits<std::streamsize>::max(), '\n');
  getline(cin, id);
  P = findPlayer(PL, id);

  if(!P){

    cout << "\n\n\t\t\t\t\t\t\t\t\t\e[3m\033[1;31mNot found!\e[0m\n";return;

  } 
  else
  {

    showSkill(SL);

    cout  << "\t\t\t\t\t\t\t\t\tSelect Skill\n"
          << "\t\t\t\t\t\t\t\t\tInput skill name : "; 
    getline(cin, name);
    sAdr S = findSkill(SL, name);

    if(!S)cout << "\n\n\t\t\t\t\t\t\t\t\t\e[3m\033[1;31mNot found!\e[0m\n";
    else if(findPlayer_Skill(PL, P, S))
      cout << "\n\t\t\t\t\t\t\t\t\t\e[3mThis player already has this skill\e[0m\n";
    else
    {
      if(

      (P->player.level < S->skill.req.level) ||
      (P->player.stats.mp < S->skill.req.mp) ||
      (P->player.stats.intel < S->skill.req.intel)

      )
      cout 
      << "\n\n\t\t\t\t\t\t\t\t\t\e[3m\033[1;31mRequirement not fulfilled!\e[0m\n";
      else
      {

        cAdr C = new cNode; cAdr tail;

        if(!P->nConnect)
        {

          P->nConnect = C; C->nSkill = S; 
          cout << "\n\n\t\t\t\t\t\t\t\t\t\e[3m\033[1;32mSuccess!\e[0m\n";

        }
        else
        {

          tail = P->nConnect;
          while(tail->next)tail = tail->next;
          tail->next = C;
          C->nSkill = S;

          cout << "\n\n\t\t\t\t\t\t\t\t\t\e[3m\033[1;32mSuccess!\e[0m\n";
        }
      }
    }
  }
}
void deselectSkill(pList& PL, sList& SL){
  showPlayer(PL);

  cout  << "\t\t\t\t\t\t\t\t\tSelect player to remove its skill\n"
        << "\t\t\t\t\t\t\t\t\tInput player ID : "; 

  string id; 
  cin.ignore (std::numeric_limits<std::streamsize>::max(), '\n');
  getline(cin, id);
  pAdr P = findPlayer(PL, id);

  if(!P)cout 
  << "\n\t\t\t\t\t\t\t\t\t\e[3m\033[1;31mNot found!\033[0m\e[0m\n";
  else
  {

    showSkill_deselect(PL, P->player.id);
    cout  << "\t\t\t\t\t\t\t\t\tSelect skill to delete\n"
          << "\t\t\t\t\t\t\t\t\tInput skill name : ";

    string name; getline(cin, name);
    sAdr S = findSkill(SL, name);

    if(!S)cout << "\n\n\t\t\t\t\t\t\t\t\t\e[3m\033[1;31mNot found!\e[0m\n";
    else
    {

      cAdr C = findPlayer_Skill(PL, P, S);

      if(!C)cout 
      << "\n\t\t\t\t\t\t\t\t\t\e[3mthis skill doesnt belong to this player\e[0m";
      else
      {

        C->nSkill = nullptr;

        cout << "\n\n\t\t\t\t\t\t\t\t\t\e[3m\033[1;32mSuccess!\e[0m";
      }
    }
  }
}

pAdr findPlayer(pList PL,string ID){
  pAdr P = PL.head; pAdr buff = nullptr;

  while(P){

    if(P->player.id == ID)buff = P;

    P = P->next;
  }
  
  return buff;
}
sAdr findSkill(sList SL, string name){
  sAdr S = SL.head; sAdr buff = nullptr;

  while(S){

    if(S->skill.name == name)buff = S;

    S = S->next;
  }

  return buff;
}
cAdr findPlayer_Skill(pList PL, pAdr P, sAdr S){
  cAdr C = P->nConnect;
  cAdr buff = nullptr;

  while(C){

    if(C->nSkill == S)buff = C;
    C = C->next;
  }

  return buff;
}

void removePlayer(pList& PL){
  string id; pAdr S = nullptr; pAdr trash;

  showPlayer(PL);

  cout << "\t\t\t\t\t\t\t\t\t\e[1mPlayer to delete ?\e[0m\n";
  cout << "\t\t\t\t\t\t\t\t\tInsert player ID : ";

  cin.ignore (std::numeric_limits<std::streamsize>::max(), '\n');
  getline(cin, id);

  S = findPlayer(PL, id); 

  if(!S)cout << "\n\n\t\t\t\t\t\t\t\t\t\e[3m\033[1;31mNot found!\e[0m\n";
  else
  {

    if(PL.head == PL.tail)
    {

      PL.head = nullptr;

      cout 
      << "\n\n\t\t\t\t\t\t\t\t\t\e[3m\033[1;32mPlayer deleted successfully\e[0m\n";
    }
    else
    {
      if(S == PL.head){

        trash = PL.head;
        PL.head = trash->next;

        trash->next = nullptr;
        PL.head->prev = nullptr;
        trash->nConnect = nullptr;

        PL.n--;

        cout 
        << "\n\n\t\t\t\t\t\t\t\t\t\e[3m\033[1;32mPlayer deleted successfully\e[0m\n";
      } else if(S == PL.tail){

        trash = PL.tail;
        PL.tail = trash->prev;

        trash->next = nullptr;
        trash->prev = nullptr;
        PL.tail->next = nullptr;
        trash->nConnect = nullptr;

        PL.n--;

        cout 
        << "\n\n\t\t\t\t\t\t\t\t\t\e[3m\033[1;32mPlayer deleted successfully\e[0m\n";
      } else{

        trash = S;
        S->prev->next = S->next;
        S->next->prev = S->prev;

        trash->prev = nullptr;
        trash->next = nullptr;
        trash->nConnect = nullptr;

        PL.n--;

        cout 
        << "\n\n\t\t\t\t\t\t\t\t\t\e[3m\033[1;32mPlayer deleted successfully\e[0m\n";
      }
    }
  }
}
void removeSkill(sList& SL, pList& PL){
  string name; sAdr S = nullptr; sAdr trash;
  bool flag = true;
  
  showSkill(SL);

  cout << "\n\t\t\t\t\t\t\t\t\t\e[1mSkill to delete ?\e[0m\n";
  cout << "\t\t\t\t\t\t\t\t\tInsert name : ";

  cin.ignore (std::numeric_limits<std::streamsize>::max(), '\n');
  getline(cin, name);

  S = findSkill(SL, name);

  if(!S)cout << "\n\n\t\t\t\t\t\t\t\t\t\e[3m\033[1;31mNot found!\e[0m\n";
  else
  {
    if(SL.head == SL.tail)
    {

      trash = SL.head;

      trash = nullptr;
      SL.head = nullptr;

      cout
      << "\n\n\t\t\t\t\t\t\t\t\t\e[3m\033[1;32mSkill deleted successfully\e[0m\n";
    }
    else
    {
      if(S == SL.head){

        trash = SL.head;
        SL.head = trash->next;

        trash->next = nullptr;
        SL.head->prev = nullptr;

        trash = nullptr;

        SL.n--;

        cout 
        <<  "\n\n\t\t\t\t\t\t\t\t\t\e[3m\033[1;32mSkill deleted successfully\e[0m\n";
      } else if(S == SL.tail){

        trash = SL.tail;
        SL.tail = trash->prev;

        trash->next = nullptr;
        trash->prev = nullptr;
        SL.tail->next = nullptr;

        trash = nullptr;

        SL.n--;

        cout 
        <<  "\n\n\t\t\t\t\t\t\t\t\t\e[3m\033[1;32mSkill deleted successfully\e[0m\n";
      } else{
        
        trash = S;
        S->prev->next = S->next;
        S->next->prev = S->prev;
        trash->prev = nullptr;
        trash->next = nullptr;

        trash = nullptr;

        SL.n--;

        cout 
        <<   "\n\n\t\t\t\t\t\t\t\t\t\e[3m\033[1;32mSkill deleted successfully\e[0m\n";
      }
    }

    pAdr P = PL.head;
    cAdr temp = nullptr, buff = P->nConnect;

    while(P){

      while(buff && buff->nSkill->skill.name != name){

        temp = buff;
        buff = buff->next;
      }

      if(!buff)return;

      if(!temp)P->nConnect = buff->next;
      else temp->next = buff->next;

      P = P->next;
    }
  }
}

void showSkill(sList SL){
  sAdr S = SL.head; int i = 0; 

  cout << "\n\n\n";
  cout << "\t\t\t\t\t\t\t\t\t\e[1m   LIST SKILL   \e[0m\n";

  if(!S)cout << "\n\n\t\t\t\t\t\t\t\t\t\e[3m\033[1;33m     empty\e[0m\n\n";

  while(S){

    cout << "\t\t\t\t\t\t\t\t\tName             : " 
    << S->skill.name;
    cout << "\n\t\t\t\t\t\t\t\t\tType             : " 
    << S->skill.type;
    cout << "\n\t\t\t\t\t\t\t\t\tDescription      : " 
    << S->skill.desc;
    cout << "\n\t\t\t\t\t\t\t\t\tDamage           : " 
    << S->skill.damage;
    cout << "\n\t\t\t\t\t\t\t\t\tMana Consumption : " 
    << S->skill.mp_cons;

    cout << "\n\t\t\t\t\t\t\t\t\t--Skill Requirements--\n";
    cout << "\t\t\t\t\t\t\t\t\tLevel            : "; cout 
    << S->skill.req.level;
    cout << "\n\t\t\t\t\t\t\t\t\tIntelligence     : "; cout 
    << S->skill.req.intel;
    cout << "\n\t\t\t\t\t\t\t\t\tMana             : "; cout 
    << S->skill.req.mp 
    << "\n\n";

    S = S->next;
  }
}
void showPlayer(pList PL){
  pAdr P = PL.head; int i = 1;

  cout << "\n\n";
  cout << "\t\t\t\t\t\t\t\t\t\e[1m   LIST PLAYER   \e[0m\n";

  if(!P)cout << 
  "\n\n\t\t\t\t\t\t\t\t\t\e[3m\033[1;33m     empty\e[0m\n\n";
  
  while(P){

    cout << "\t\t\t\t\t\t\t\t\tPLAYER " << i++;
    cout << "\n\t\t\t\t\t\t\t\t\tID           : " 
    << P->player.id;
    cout << "\n\t\t\t\t\t\t\t\t\tName         : " 
    << P->player.name;
    cout << "\n\t\t\t\t\t\t\t\t\tLevel        : " 
    << P->player.level;

    cout << "\n\t\t\t\t\t\t\t\t\t--Player Status--\n";
    cout << "\t\t\t\t\t\t\t\t\tHP           : " 
    << P->player.stats.hp;
    cout << "\n\t\t\t\t\t\t\t\t\tMP           : " 
    << P->player.stats.mp;
    cout << "\n\t\t\t\t\t\t\t\t\tStrength     : " 
    << P->player.stats.strength;
    cout << "\n\t\t\t\t\t\t\t\t\tAgility      : " 
    << P->player.stats.agility;
    cout << "\n\t\t\t\t\t\t\t\t\tIntelligence : " 
    << P->player.stats.intel;
    cout << "\n\t\t\t\t\t\t\t\t\tStamina      : " 
    << P->player.stats.stamina
    << "\n\n";

    P = P->next;
  }
}
void showAll(pList PL, sList SL){
  pAdr P = PL.head; int i = 1; cAdr C;

  cout << "\n\n";
  cout << "\t\t\t\t\t\t\t\t\t\e[1m   A L L   L I S T   \e[0m\n";

  if(!P)cout << "\n\n\t\t\t\t\t\t\t\t\t\e[3m\033[1;33m     empty\e[0m\n\n";
  
  while(P){

    int n = 1;

    cout << "\n\t\t\t\t\t\t\t\t\t\e[1mPLAYER\e[0m " << i++;
    cout << "\n\t\t\t\t\t\t\t\t\tID         : " 
    << P->player.id;
    cout << "\n\t\t\t\t\t\t\t\t\tName       : " 
    << P->player.name;
    cout << "\n\t\t\t\t\t\t\t\t\tLevel      : " 
    << P->player.level;

    C = P->nConnect;

    cout << "\n\t\t\t\t\t\t\t\t\t\e[1mSKILLS\e[0m";

    if(!C || !C->nSkill)cout << "\n\n\t\t\t\t\t\t\t\t\t\e[3m\033[1;33m     empty\e[0m\n\n";
    else
    {
      while(C){

      if(C->nSkill){

        cout << "\n\t\t\t\t\t\t\t\t\tSkill   "
        << n++;
        cout << "\n\t\t\t\t\t\t\t\t\tName             : " 
        << C->nSkill->skill.name;
        cout << "\n\t\t\t\t\t\t\t\t\tType             : " 
        << C->nSkill->skill.type;
        cout << "\n\t\t\t\t\t\t\t\t\tDescription      : " 
        << C->nSkill->skill.desc;
        cout << "\n\t\t\t\t\t\t\t\t\tDamage           : " 
        << C->nSkill->skill.damage;
        cout << "\n\t\t\t\t\t\t\t\t\tMana Consumption : " 
        << C->nSkill->skill.mp_cons
        << "\n";
      }

      C = C->next;
      }
    }

    P = P->next;
  }
}
void showPlayer_skillBased(pList PL, sList SL, string name){
  showSkill(SL);
  
  cout << "\t\t\t\t\t\t\t\t\tInput skill name : ";

  cin.ignore (std::numeric_limits<std::streamsize>::max(), '\n');
  getline(cin, name);

  cout << "\t\t\t\t\t\t\t\t\tShowing player with the skill " << name << endl;

  sAdr S = findSkill(SL, name); int i = 1; bool flag = false;

  if(!S)cout 
  << "\n\n\t\t\t\t\t\t\t\t\t\e[3m\033[1;31mNot found!\033[0m\e[0m\n";
  else
  {

    pAdr P = PL.head; cout << "\n";
    
    while(P)
    {

      if(findPlayer_Skill(PL, P, S))
      {

        flag = true;

        cout << "\t\t\t\t\t\t\t\t\tPLAYER " << i++;
        cout << "\n\t\t\t\t\t\t\t\t\tID           : " 
        << P->player.id;
        cout << "\n\t\t\t\t\t\t\t\t\tName         : " 
        << P->player.name;
        cout << "\n\t\t\t\t\t\t\t\t\tLevel        : " 
        << P->player.level;
      }

      P = P->next;
    }

    if(!flag)cout 
    <<  "\n\t\t\t\t\t\t\t\t\t\e[3mthis skill belongs to no player\e[0m\n";
  }
}
void showSkill_playerBased(pList PL, string id){
  pAdr P = nullptr; int n = 1;
  
  showPlayer(PL);

  cout  << "\t\t\t\t\t\t\t\t\tSelect player to show\n"
        << "\t\t\t\t\t\t\t\t\tInput player ID : ";

  cin.ignore (std::numeric_limits<std::streamsize>::max(), '\n');
  getline(cin, id);

  P = findPlayer(PL, id);

  if(!P)cout << "\n\n\t\t\t\t\t\t\t\t\t\e[3m\033[1;31mNot found!\e[0m\n";
  else
  {

    cout << "\n\t\t\t\t\t\t\t\t\tID           : " << P->player.id;
    cout << "\n\t\t\t\t\t\t\t\t\tName         : " << P->player.name;
    cout << "\n\t\t\t\t\t\t\t\t\tLevel        : " << P->player.level;
    cout << "\n\t\t\t\t\t\t\t\t\t\e[1mPlayer skills :\e[0m\n";

    cAdr C = P->nConnect;

    if(!C)cout 
    << "\n\t\t\t\t\t\t\t\t\t\e[3mThis player has no skill selected\e[0m\n";
    else
    {
      while(C)
      {

        if(C->nSkill){

          cout << "\n\t\t\t\t\t\t\t\t\tSkill  "
          << n++;
          cout << "\t\t\t\t\t\t\t\t\tName             : " 
          << C->nSkill->skill.name;
          cout << "\n\t\t\t\t\t\t\t\t\tType             : " 
          << C->nSkill->skill.type;
          cout << "\n\t\t\t\t\t\t\t\t\tDescription      : " 
          << C->nSkill->skill.desc;
          cout << "\n\t\t\t\t\t\t\t\t\tDamage           : " 
          << C->nSkill->skill.damage;
          cout << "\n\t\t\t\t\t\t\t\t\tMana Consumption : " 
          << C->nSkill->skill.mp_cons
          << "\n\n";
        }

        C = C->next;
      }
    }
  }
}
void showSkill_deselect(pList PL, string id){
  pAdr P = findPlayer(PL, id);

  if(!P)cout << "\n\n\t\t\t\t\t\t\t\t\t\e[3m\033[1;31mNot found!\e[0m\n";
  else
  {

    cout << "\n\t\t\t\t\t\t\t\t\tID           : " << P->player.id;
    cout << "\n\t\t\t\t\t\t\t\t\tName         : " << P->player.name;
    cout << "\n\t\t\t\t\t\t\t\t\tLevel        : " << P->player.level;
    cout << "\n\t\t\t\t\t\t\t\t\t\e[1mPlayer skills :\e[0m\n";

    cAdr C = P->nConnect;

    if(!C)cout 
    << "\n\t\t\t\t\t\t\t\t\t\e[3mThis player has no skill selected\e[0m\n";
    else
    {
      while(C)
      {

        if(C->nSkill){

          cout << "\t\t\t\t\t\t\t\t\tName             : " 
          << C->nSkill->skill.name;
          cout << "\n\t\t\t\t\t\t\t\t\tType             : " 
          << C->nSkill->skill.type;
          cout << "\n\t\t\t\t\t\t\t\t\tDescription      : " 
          << C->nSkill->skill.desc;
          cout << "\n\t\t\t\t\t\t\t\t\tDamage           : " 
          << C->nSkill->skill.damage;
          cout << "\n\t\t\t\t\t\t\t\t\tMana Consumption : " 
          << C->nSkill->skill.mp_cons
          << "\n\n";
        }

        C = C->next;
      }
    }
  }
}

int selectMenu(){
  int n;

  system("cls");

  cout << "\n\t\t\t\t\t\t\t\t\t\e[7m ----- M E N U ----- \e[0m\n";
  cout << "\n\t\t\t\t\t\t\t\t\t 1. Add new\n";
  cout << "\n\t\t\t\t\t\t\t\t\t 2. Delete\n";
  cout << "\n\t\t\t\t\t\t\t\t\t 3. Show List\n";
  cout << "\n\t\t\t\t\t\t\t\t\t 4. Skill selection\n";
  cout << "\n\t\t\t\t\t\t\t\t\t 5. Find\n";
  cout << "\n\t\t\t\t\t\t\t\t\t 0. Clear Program\n" << endl;

  cout << "\n\n\t\t\t\t\t\t\t\t\t--> "; cin >> n; 

  cin.ignore (std::numeric_limits<std::streamsize>::max(), '\n');

  if(n == 0){
    system("cls");

    cout << "\n\n\n\t\t\t\t\t\t\t\t\tQuitting Program";

    for(auto i = 4; i--;){
      Sleep(750); cout << ".";
    }
  }
  else if(n > 5)
  {

    cout << "\n\n\t\t\t\t\t\t\t\t\t\e[3m\033[1;31munknown input\e[0m\n";
    cout << "\n\n\n\t\t\t\t\t\t\t\t\t";system("pause");
  }

  return n;
}
void menu(){
  sList SL; pList PL; 
  Skill skill; Player player;
  string name, run; int input; string id; pAdr P;

  // system("cls");
  // cout << "Entering sequence";
  // for(auto i = 5; i--;){
  //   Sleep(1000); cout << " .";
  // }

  while(input != 0){

    system("cls");

    switch (input) {
      case 1:
        int n;

        cout << "\n\n\n\t\t\t\t\t\t\t\t\t1. Add new player\n";
        cout << "\n\t\t\t\t\t\t\t\t\t2. Add new skill\n";
        cout << "\n\n\t\t\t\t\t\t\t\t\t--> "; cin >> n; 

        if(n == 1)insertPlayer(PL, playerAlloc(PL));
        else if(n == 2)insertSkill(SL, skillAlloc(SL));
        else
          {

            cout 
            << "\n\n\t\t\t\t\t\t\t\t\t\e[3m\033[1;31munknown input\e[0m\n";
          }

        cout << "\n\n\n\t\t\t\t\t\t\t\t\t";system("pause");

        break;

      case 2:
        cout << "\n\n\n\t\t\t\t\t\t\t\t\t1. Delete player\n";
        cout << "\n\t\t\t\t\t\t\t\t\t2. Delete skill\n";
        cout << "\n\n\t\t\t\t\t\t\t\t\t--> "; cin >> n; 
        
        if(n == 1)removePlayer(PL);
        else if(n == 2)removeSkill(SL, PL);
        else
          {
            cout 
            <<  "\n\n\t\t\t\t\t\t\t\t\t\e[3m\033[1;31munknown input\e[0m\n";
          }

        cout << "\n\n\n\t\t\t\t\t\t\t\t\t";system("pause");

        break;

      case 3:
        cout << "\n\n\n\t\t\t\t\t\t\t\t\t1. Player list\n";
        cout << "\n\t\t\t\t\t\t\t\t\t2. Skill list\n";
        cout << "\n\t\t\t\t\t\t\t\t\t3. Show a player skill list\n";
        cout << "\n\t\t\t\t\t\t\t\t\t4. Show player list based on a skill\n";
        cout << "\n\t\t\t\t\t\t\t\t\t5. Show all player with all their skills\n";

        cout << "\n\n\t\t\t\t\t\t\t\t\t--> "; cin >> n; 

        if(n == 1)showPlayer(PL);
        else if(n == 2)showSkill(SL);
        else if(n == 3)showSkill_playerBased(PL, id);
        else if(n == 4)showPlayer_skillBased(PL, SL, name);
        else if(n == 5)showAll(PL, SL);
        else
          {
            cout << "\n\n\t\t\t\t\t\t\t\t\t\e[3m\033[1;31munknown input\e[0m\n";
          }

        cout << "\n\n\n\t\t\t\t\t\t\t\t\t";system("pause");

        break;

      case 4:
        cout << "\n\n\n\t\t\t\t\t\t\t\t\t1. Select skill for a player\n";
        cout << "\n\t\t\t\t\t\t\t\t\t2. Deselect a player's skill\n";
        cout << "\n\n\t\t\t\t\t\t\t\t\t--> "; cin >> n; 

        if(n == 1)selectSkill(PL, SL);
        else if(n == 2)deselectSkill(PL, SL);
        else
          {
            cout << "\n\n\t\t\t\t\t\t\t\t\t\e[3m\033[1;31munknown input\e[0m\n";
          }

        cout << "\n\n\n\t\t\t\t\t\t\t\t\t";system("pause");

        break;

      case 5:
        cout << "\n\n\n\t\t\t\t\t\t\t\t\t1. Find player\n";
        cout << "\n\n\t\t\t\t\t\t\t\t\t2. Find skill\n";

        string input;

        cout << "\n\n\t\t\t\t\t\t\t\t\t--> "; cin >> n; 

        if(n == 1){
          cout << "\n\t\t\t\t\t\t\t\t\tInsert player ID : "; 

          cin.ignore (std::numeric_limits<std::streamsize>::max(), '\n');
          getline(cin, input);

          pAdr P = findPlayer(PL, input);
          
          if(!P)cout << "\n\n\t\t\t\t\t\t\t\t\t\e[3m\033[1;31mNot found!\e[0m\n";
          else
          {

            cout << "\n\n\t\t\t\t\t\t\t\t\t\e[3m\033[1;32mPlayer found!\e[0m\n\n";

            cout << "\n\t\t\t\t\t\t\t\t\tID           : " << P->player.id;
            cout << "\n\t\t\t\t\t\t\t\t\tName         : " << P->player.name;
            cout << "\n\t\t\t\t\t\t\t\t\tLevel        : " << P->player.level;
          }
        }
        else if(n == 2){
          cout << "\n\t\t\t\t\t\t\t\t\tInsert skill name : "; 

          cin.ignore (std::numeric_limits<std::streamsize>::max(), '\n');
          getline(cin, input);

          sAdr S = findSkill(SL, input);

          if(!S)cout << "\n\n\t\t\t\t\t\t\t\t\t\e[3m\033[1;31mNot found!\e[0m\n";
          else
          {

            cout << "\n\n\t\t\t\t\t\t\t\t\t\e[3m\033[1;32mSkill found!\e[0m\n\n";

            cout << "\t\t\t\t\t\t\t\t\tName             : " 
            << S->skill.name;
            cout << "\n\t\t\t\t\t\t\t\t\tType             : " 
            << S->skill.type;
            cout << "\n\t\t\t\t\t\t\t\t\tDescription      : " 
            << S->skill.desc;
            cout << "\n\t\t\t\t\t\t\t\t\tDamage           : " 
            << S->skill.damage;
            cout << "\n\t\t\t\t\t\t\t\t\tMana Consumption : " 
            << S->skill.mp_cons;
          }
        }
        else
          {
            cout << "\n\n\t\t\t\t\t\t\t\t\t\e[3m\033[1;31munknown input\e[0m\n";
          }

        cout << "\n\n\n\t\t\t\t\t\t\t\t\t";system("pause");

        break;
    }
    input = selectMenu();
  }
}