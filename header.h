#pragma once
#include <bits/stdc++.h>
#include <windows.h>

using namespace std;

struct Player{
    string id, name;
    int level;

    struct Status
    {
        int hp, mp, strength, agility, intel, stamina;
    }stats;
};

struct Skill{
    struct Requirement
    {
        int level, mp, intel;
    }req;

    string name, type, desc;
    int level = 1, damage, mp_cons;
};

typedef struct sNode{
    Skill skill;
    sNode *next = nullptr;
    sNode *prev = nullptr;
}*sAdr;

struct sList{
    sAdr head = nullptr;
    sAdr tail = nullptr;
    int n = 0;
};

typedef struct cNode{
    cNode *next = nullptr;
    sAdr nSkill = nullptr;
}*cAdr;

typedef struct pNode{
    Player player;
    pNode *next = nullptr;
    pNode *prev = nullptr;
    cAdr nConnect = nullptr;
}*pAdr;

struct pList{
    pAdr head = nullptr;
    pAdr tail = nullptr;
    int n = 0;
};

sAdr skillAlloc(sList SL);//
pAdr playerAlloc(pList PL);//
void insertSkill(sList& SL, sAdr input);//
void insertPlayer(pList& PL, pAdr input);//
void selectSkill(pList& PL, sList& SL);
void deselectSkill(pList& PL, sList& SL);

pAdr findPlayer(pList PL,string ID); 
sAdr findSkill(sList SL, string name); 
cAdr findPlayer_Skill(pList PL, pAdr P, sAdr S);

void removePlayer(pList& PL);//
void removeSkill(sList& SL, pList& PL);//

void showSkill(sList SL); //
void showPlayer(pList PL); //
void showAll(pList PL, sList SL);
void showPlayer_skillBased(pList PL, sList SL, string name);
void showSkill_playerBased(pList PL, string id);
void showSkill_deselect(pList PL, string id);

int selectMenu();
void menu();