#pragma once

struct Package{
    int pkgID = 0;
    int priority = 0;
    int pendingDeps = 0;
    bool built = 0;

    Package() = default;
    Package(int id, int prio, int deps, bool isBuilt = false );

     /*
     * Returns true when prerequisites are satisfied and the package
     * has not yet been built.
     */
 bool isReady() const;
  
};

