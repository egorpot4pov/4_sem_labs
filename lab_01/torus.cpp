#include <set>
#include <gmsh.h>

int main(int argc, char** argv) {
    gmsh::initialize();

    gmsh::model::add("torus");

    float lc = 0.01;

    float a = 0.4;
    float r = 0.1;
    float r_in = 0.06;
/*
    gmsh::model::geo::addPoint(0, 0, -r, lc, 5);
    gmsh::model::geo::addPoint(a + r, 0, -r, lc, 1);
    gmsh::model::geo::addPoint(0, a + r, -r, lc, 2);
    gmsh::model::geo::addPoint(-(a + r), 0, -r, lc, 3);
    gmsh::model::geo::addPoint(0, -(a + r), -r, lc, 4);

    gmsh::model::geo::addPoint(0, 0, -0, lc, 10);
    gmsh::model::geo::addPoint(a, 0, -0, lc, 6);
    gmsh::model::geo::addPoint(0, a, -0, lc, 7);
    gmsh::model::geo::addPoint(-(a), 0, -0, lc, 8);
    gmsh::model::geo::addPoint(0, -(a), -0, lc, 9);

    gmsh::model::geo::addPoint(0, 0, r, lc, 15);
    gmsh::model::geo::addPoint(a + r, 0, r, lc, 11);
    gmsh::model::geo::addPoint(0, a + r, r, lc, 12);
    gmsh::model::geo::addPoint(-(a + r), 0, r, lc, 13);
    gmsh::model::geo::addPoint(0, -(a + r), r, lc, 14);

    gmsh::model::geo::addPoint(a + 2 * r, 0, r, lc, 16);
    gmsh::model::geo::addPoint(0, a + 2 * r, r, lc, 17);
    gmsh::model::geo::addPoint(-(a + 2 * r), 0, r, lc, 18);
    gmsh::model::geo::addPoint(0, -(a + 2 * r), r, lc, 19);

    gmsh::model::geo::addCircleArc(1, 5, 2, 1);
    gmsh::model::geo::addCircleArc(2, 5, 6, 2);
    gmsh::model::geo::addCircleArc(3, 5, 4, 3);
    gmsh::model::geo::addCircleArc(4, 5, 1, 4);

    gmsh::model::geo::addCircleArc(6, 10, 7, 5);
    gmsh::model::geo::addCircleArc(7, 10, 8, 6);
    gmsh::model::geo::addCircleArc(8, 10, 9, 7);
    gmsh::model::geo::addCircleArc(9, 10, 6, 8);

    gmsh::model::geo::addCircleArc(11, 15, 12, 9);
    gmsh::model::geo::addCircleArc(12, 15, 13, 10);
    gmsh::model::geo::addCircleArc(13, 15, 14, 11);
    gmsh::model::geo::addCircleArc(14, 15, 11, 12);

    gmsh::model::geo::addCircleArc(16, 10, 17, 13);
    gmsh::model::geo::addCircleArc(17, 10, 18, 14);
    gmsh::model::geo::addCircleArc(18, 10, 19, 15);
    gmsh::model::geo::addCircleArc(19, 10, 16, 16);
    */

    gmsh::model::occ::addPoint(a, 0, -r, lc, 1);
    gmsh::model::occ::addPoint(a + r, 0, 0, lc, 2);
    gmsh::model::occ::addPoint(a, 0, r, lc, 3);
    gmsh::model::occ::addPoint(a - r, 0, 0, lc, 4);
    gmsh::model::occ::addPoint(a, 0, 0, lc, 5);

    gmsh::model::occ::addCircleArc(1, 5, 2, 1);
    gmsh::model::occ::addCircleArc(2, 5, 3, 2);
    gmsh::model::occ::addCircleArc(3, 5, 4, 3);
    gmsh::model::occ::addCircleArc(4, 5, 1, 4);

    gmsh::model::occ::addPoint(a, 0, -r_in, lc, 6);
    gmsh::model::occ::addPoint(a + r_in, 0, 0, lc, 7);
    gmsh::model::occ::addPoint(a, 0, r_in, lc, 8);
    gmsh::model::occ::addPoint(a - r_in, 0, 0, lc, 9);

    gmsh::model::occ::addCircleArc(6, 5, 7, 5);
    gmsh::model::occ::addCircleArc(7, 5, 8, 6);
    gmsh::model::occ::addCircleArc(8, 5, 9, 7);
    gmsh::model::occ::addCircleArc(9, 5, 6, 8);

    gmsh::model::occ::addCurveLoop({1, 2, 3, 4}, 1);
    gmsh::model::occ::addCurveLoop({5, 6, 7, 8}, 2);
    gmsh::model::occ::addPlaneSurface({1, -2}, 1);
    
    std::vector<std::pair<int, int>> vec;
    gmsh::model::occ::revolve({{2, 1}}, 0.0, 0.0, 0.0, 0.0, 0.0, 1.0, M_PI * 2, vec);

    gmsh::model::occ::synchronize();

    gmsh::model::mesh::generate(3);

    gmsh::write("torus.msh");

    std::set<std::string> args(argv, argv + argc);
    if (!args.count("-nopopup")) gmsh::fltk::run();

    gmsh::finalize();

    return 0;



}