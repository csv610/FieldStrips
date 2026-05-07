#include <iostream>
using namespace std;

#include "visualization/Viewer.h"
#include "DenseMatrix.h"
using namespace DDG;

#include <unistd.h>

int main( int argc, char** argv )
{
   srand( time( NULL ));
   Viewer viewer;

#ifdef SP_COMPILE_COMMAND_LINE
   if( argc == 2 && (string(argv[1]) == "-h" || string(argv[1]) == "--help") )
   {
      cerr << "usage: " << argv[0] << " input.obj" << endl;
      return 0;
   }

   if( argc != 2 )
   {
      cerr << "usage: " << argv[0] << " input.obj" << endl;
      return 1;
   }

   viewer.mesh.read( argv[1] );
   cerr << "Loaded mesh with " << viewer.mesh.vertices.size() << " vertices and " << viewer.mesh.faces.size() << " faces" << endl;
   cerr << "Creating display list..." << endl;
#endif

viewer.init();
   viewer.updateDisplayList();
   cerr << "Display list created." << endl;

    return 0;
}