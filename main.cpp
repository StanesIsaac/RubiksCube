#include <iostream>
#include "RubiksCube3DArray.cpp"
#include "dfsSolver.cpp"
#include "bfsSolver.cpp"
#include "IDDFSsolver.cpp"
#include "idaStarSolver.cpp"
#include "PatternDatabases//CornerPatternDatabase.h"
// TIP To <b>Run</b> code, press <shortcut actionId="Run"/> or click the <icon src="AllIcons.Actions.Execute"/> icon in the gutter.

void dfstest() {
    RubiksCube3DArray cb;
    //cb.randomShuffleCube(8);
    cb.l();
    cb.r();
    cb.u();
    cb.d();
    //cout<<cb.isSolved()<<'\n';
    //cb.print();
    DfsSolver solver(cb,8);
    cout<<solver.solve()<<'\n';
    //return solver.solve();
    vector<RubiksCube::MOVE>vec = solver.moves;
    for (int i=0;i<vec.size();i++) {
        cout<<(RubiksCube::getMove(vec[i]))<<" ";
    }
}

void bfstest() {
    RubiksCube3DArray cube;
    cube.print();

    vector<RubiksCube::MOVE> shuffle_moves = cube.randomShuffleCube(4);
    for(auto move: shuffle_moves) cout << cube.getMove(move) << " ";
    cout << "\n";
    cube.print();

    bfsSolver<RubiksCube3DArray, Hash3d> bfsSolver(cube);
    vector<RubiksCube::MOVE> solve_moves = bfsSolver.solve();

    for(auto move: solve_moves) cout << cube.getMove(move) << " ";
    cout << "\n";
    bfsSolver.cube.print();
}

void iddfstest() {
    RubiksCube3DArray cube;
    cube.print();
    vector<RubiksCube::MOVE> shuffle_moves = cube.randomShuffleCube(8);
    for(auto move: shuffle_moves) cout << cube.getMove(move) << " ";
    cout << "\n";
    cube.print();
    IDDFSsolver<RubiksCube3DArray> iddfsSolver(cube,9);
    vector<RubiksCube::MOVE> solve_moves = iddfsSolver.solve();

    for(auto move: solve_moves) cout << cube.getMove(move) << " ";
    cout << "\n";
}

// void idaStartest() {
//     RubiksCube3DArray cube;
//     cube.print();
//     cube.l();
//     cube.r();
//     cube.u2();
//     cube.d();
//     idaStarSolver<RubiksCube3DArray> solver(cube);
//     vector<RubiksCube::MOVE>vec = solver.solve();
//
//     for(auto move: vec) cout << cube.getMove(move) << " ";
//     cout << "\n";
//
// }

void patternDBtest() {
    CornerPatternDatabase db;
    int bad = 0;
    for (int t = 0; t < 5000; t++) {
        RubiksCube3DArray c;
        c.randomShuffleCube(t % 30);          // t = 0 also tests the solved cube
        CornerState a = db.read(c);
        CornerState b = db.fromIndex(db.getIndex(a));
        if (a.perms != b.perms || a.ori != b.ori) bad++;
    }
    cout << "bad = " << bad << "\n";          // must be 0
}

void movetableTest() {
    CornerPatternDatabase db;
    db.buildMoveTables<RubiksCube3DArray>();
    int bad=0;
    for (int i=0;i<20;i++) {
        RubiksCube3DArray c;
        CornerState bfr = db.read(c);
        vector<RubiksCube::MOVE> mv = c.randomShuffleCube(i);
        CornerState after = db.read(c);
        for (auto& mve : mv) {
            bfr = db.apply(bfr,static_cast<int>(mve));
        }
        for (int j=0;j<8;j++) {
            if (bfr.perms[j]!=after.perms[j] or bfr.ori[j]!= after.ori[j]){
                bad++;
                break;
            }
        }
    }
    cout<<bad<<'\n';
}

void finalPdbTest() {
    CornerPatternDatabase db;
    db.build<RubiksCube3DArray>();
}

void iotest() {
    NibbleArray a(100), b(100);
    for (int i = 0; i < 100; i++) a.set(i, i % 12);
    cout << b.load("missing.bin") << "\n";
    cout << a.save("test.bin")<< "\n";
    cout << b.load("test.bin")<< "\n";
    int bad = 0;
    for (int i = 0; i < 100; i++) bad += (a.get(i) != b.get(i));
    cout << bad << "\n";
}

CornerPatternDatabase final_test() {
    string path = "C:/Users/Stanes Isaac/CLionProjects/RubiksCube/corner.pdb";
    CornerPatternDatabase db;
    if (!db.load(path)) {
        cout << "No saved table, building...\n";
        db.build<RubiksCube3DArray>();
        if (!db.save(path)) cout<<"Could not save\n";
    }
    return db;
}

void getNumMovesTest() {
    string path = "C:/Users/Stanes Isaac/CLionProjects/RubiksCube/corner.pdb";
    RubiksCube3DArray c;
    CornerPatternDatabase db;
    db.load(path);
    cout << db.getHeuristics(c) << "\n";
    c.r();
    cout << db.getHeuristics(c) << "\n";
    c.u();
    cout << db.getHeuristics(c) << "\n";

    int bad = 0;
    for (int t = 0; t < 1000; t++) {
        RubiksCube3DArray d;
        int n = t % 20;
        d.randomShuffleCube(n);
        if (db.getHeuristics(d) > n) bad++;
    }
    cout << bad << "\n";
}

void idaStar(CornerPatternDatabase& db) {
    RubiksCube3DArray cb;
    cb.l();cb.r();cb.u();
    idaStarSolver<RubiksCube3DArray> solver(cb,db);
    vector<RubiksCube::MOVE>vec = solver.solve();
    for(auto move: vec) cout << cb.getMove(move) << " ";
    cout << "\n";
}

int main() {
    // // int t =1;
    // while (t--) {
    //     idaStartest();
    // }
    // cube.print();
    //patternDBtest();
    //movetableTest();
    //finalPdbTest();
    //iotest();
    // final_test();
    // getNumMovesTest();
    string path = "C:/Users/Stanes Isaac/CLionProjects/RubiksCube/corner.pdb";
    CornerPatternDatabase db;
    db.load(path);
    idaStar(db);
}