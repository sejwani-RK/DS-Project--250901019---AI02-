#include"Package.h"
#include<iostream>

Package::Package(int id, int prio, int deps, bool isBuilt)
    : pkgID(id), priority(prio), pendingDeps(deps), built(isBuilt) {}

bool Package::isReady() const {
    return !built && pendingDeps == 0;
};
