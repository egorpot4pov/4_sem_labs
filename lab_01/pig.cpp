#include <set>
#include <cmath>
#include <gmsh.h>

int main(int argc, char **argv)
{
  gmsh::initialize();
  gmsh::option::setNumber("Mesh.Algorithm", 1); // 1: MeshAdapt (самый живучий)
gmsh::option::setNumber("Mesh.AngleToleranceFacetOverlap", 0.1);

  gmsh::model::add("pig");

  try {
    gmsh::merge("/home/ubun/4_sem/lab_01/pig_poly_large.stl");
  } catch(...) {
    gmsh::logger::write("Could not load STL mesh: bye!");
    gmsh::finalize();
    return 0;
  }

  
  double angle = 80;
    bool includeBoundary = true;
    double curveAngle = 180;

    gmsh::model::mesh::createTopology();
  gmsh::model::mesh::classifySurfaces(angle * M_PI / 180., includeBoundary, false);

  gmsh::model::mesh::createTopology();
  gmsh::model::mesh::createGeometry();

 
  std::vector<std::pair<int, int> > s;
  gmsh::model::getEntities(s, 2);
  std::vector<int> sl;
  for(auto surf : s) sl.push_back(surf.second);
  int l = gmsh::model::geo::addSurfaceLoop(sl);
  gmsh::model::geo::addVolume({l});

  gmsh::model::geo::synchronize();

  bool funny = false; // false;
  int f = gmsh::model::mesh::field::add("MathEval");
  if(funny)
    gmsh::model::mesh::field::setString(f, "F", "2*sin((x+y)/5) + 3");
  else
    gmsh::model::mesh::field::setString(f, "F", "2");
  gmsh::model::mesh::field::setAsBackgroundMesh(f);

  gmsh::model::mesh::generate(3);

  gmsh::write("pig.msh");

  // Launch the GUI to see the results:
  std::set<std::string> args(argv, argv + argc);
  if(!args.count("-nopopup")) gmsh::fltk::run();

  gmsh::finalize();
  return 0;
}