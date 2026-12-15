//
// Created by Stanes Isaac on 11-12-2026.
//

#ifndef RUBIKSCUBE_CORNERPATTERNDATABASE_H
#define RUBIKSCUBE_CORNERPATTERNDATABASE_H

#include <bits/stdc++.h>
#include "NibbleArray.h"
#include  "../RubiksCube.h"
#include "PermutationIndexer.h"
using namespace std;

struct CornerState{
    array<uint8_t,8> perms;
    array<uint8_t,8> ori;
};

class CornerPatternDatabase {
private:
    NibbleArray nbArray{SIZE};
    PermutationIndexer<8> indexer;
    uint8_t cameFrom[18][8]{};
    uint8_t moveTwist[18][8]{};
public:
    static constexpr size_t  PERMS = 40320; // 8! corner arragements
    static constexpr size_t ORIS = 2187; // 3^7 corresponding to corner orientation
    static constexpr size_t SIZE = PERMS*ORIS; //PERMS*ORIS
    static CornerState read(const RubiksCube& cube) {
        CornerState cs;
        for (int i = 0;i<8;i++) {
            cs.perms[i] = cube.getCornerIndex(i);
            cs.ori[i] = cube.getCornerOrientation(i);
        }
        return cs;
    }
    size_t getIndex(const CornerState& cs) const{
        size_t rank = indexer.rank(cs.perms);
        size_t twist{0};
        for (int i=0;i<7;i++) {
            twist = twist*3+cs.ori[i];
        }
        return rank*ORIS+twist;
    }

    CornerState fromIndex(size_t index) const{
        size_t rank = index/ORIS;
        size_t twist = index%ORIS;
        array<uint8_t,8> perms = indexer.unrank(rank);
        array<uint8_t,8>ori;
        int sm{0};
        for (int i=6;i>=0;i--) {
            ori[i] = twist%3;
            twist = twist/3;
            sm+=ori[i];
        }
        ori[7] = (3-sm%3)%3;
        return CornerState(perms,ori);
    }

    template<class Cube>
    void buildMoveTables() {
        for (int i=0;i<=17;i++) {
            Cube cb;
            CornerState cs = read(cb.move(RubiksCube::MOVE(i)));
            for(int j=0;j<8;j++)cameFrom[i][j] = cs.perms[j];
            for(int j=0;j<8;j++)moveTwist[i][j] = cs.ori[j];
        }
    }

    CornerState apply(const CornerState& s,int m) const {
        CornerState cs;
        for (int i=0;i<8;i++) {
            cs.perms[i] = s.perms[cameFrom[m][i]];
            cs.ori[i] = (s.ori[cameFrom[m][i]]+moveTwist[m][i])%3;
        }
        return cs;
    }

    template<class Cube>
    void build() {
        buildMoveTables<Cube>();
        nbArray.reset();
        nbArray.set(0,0);
        for (int d=0;d<15;d++) {
            size_t added = 0;
            for (size_t i=0;i<SIZE;i++) {
                if (nbArray.get(i)!=d) continue;
                CornerState state = fromIndex(i);
                for (int mv=0;mv<18;mv++) {
                    size_t j = getIndex(apply(state,mv));
                    if (nbArray.get(j)==0x0F) {
                        nbArray.set(j,d+1);
                        added++;
                    }
                }

            }
            if (added==0) break;
            cout<<d+1<<" "<<added<<'\n';
        }
    }
    bool save(const string& path) const {
        return nbArray.save(path);
    }
    bool load(const string& path) {
        return nbArray.load(path);
    }
    int getHeuristics(const RubiksCube& cube) const {
        CornerState cs = read(cube);
        size_t idx = getIndex(cs);
        return nbArray.get(idx);
    }
};

#endif //RUBIKSCUBE_CORNERPATTERNDATABASE_H
