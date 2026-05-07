#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <cmath>
#include "Mesh.h"
#include "MeshIO.h"

using namespace DDG;

void printUsage( const char* progName )
{
    std::cerr << "Usage: " << progName << " <input.obj> [options]" << std::endl;
    std::cerr << "Options:" << std::endl;
    std::cerr << "  --field FILE    Load field from FILE" << std::endl;
    std::cerr << "  --degree N      Field degree (default: 2)" << std::endl;
    std::cerr << "  --output FILE   Output singularity data to FILE" << std::endl;
    std::cerr << "  --verbose       Print detailed information" << std::endl;
}

struct Singularity
{
    int faceIndex;
    double index;
    double x, y, z;
};

int main( int argc, char** argv )
{
    if( argc < 2 )
    {
        printUsage( argv[0] );
        return 1;
    }

    std::string inputPath = argv[1];
    std::string outputPath = "";
    std::string fieldPath = "";
    int fieldDegree = 2;
    bool verbose = false;

    for( int i = 2; i < argc; i++ )
    {
        std::string arg = argv[i];
        if( arg == "--field" && i + 1 < argc )
        {
            fieldPath = argv[++i];
        }
        else if( arg == "--degree" && i + 1 < argc )
        {
            fieldDegree = std::atoi( argv[++i] );
        }
        else if( arg == "--output" && i + 1 < argc )
        {
            outputPath = argv[++i];
        }
        else if( arg == "--verbose" )
        {
            verbose = true;
        }
        else if( arg == "--help" || arg == "-h" )
        {
            printUsage( argv[0] );
            return 0;
        }
    }

    std::cout << "Loading mesh from " << inputPath << "..." << std::endl;
    Mesh mesh;
    if( mesh.read( inputPath ) != 0 )
    {
        std::cerr << "Error: Could not load mesh from " << inputPath << std::endl;
        return 1;
    }

    std::cout << "Mesh loaded: " << mesh.vertices.size() << " vertices, "
              << mesh.faces.size() << " faces" << std::endl;

    mesh.fieldDegree = fieldDegree;

    if( !fieldPath.empty() )
    {
        std::cout << "Loading field from " << fieldPath << "..." << std::endl;
    }

    std::cout << "Computing globally smoothest direction field..." << std::endl;
    mesh.computeSmoothestSection();

    std::cout << "Extracting singularities..." << std::endl;
    mesh.extractSingularities();

    std::vector<Singularity> singularities;

    for( FaceCIter f = mesh.faces.begin(); f != mesh.faces.end(); f++ )
    {
        if( f->isBoundary() ) continue;

        double k = f->fieldIndex( fieldDegree );
        if( k != 0 )
        {
            Singularity s;
            s.faceIndex = f->index;
            s.index = k;
            Vector c = f->barycenter();
            s.x = c.x;
            s.y = c.y;
            s.z = c.z;
            singularities.push_back( s );
        }
    }

    std::cout << "\n=== Singularity Analysis ===" << std::endl;
    std::cout << "Total singularities: " << singularities.size() << std::endl;

    int positiveCount = 0;
    int negativeCount = 0;
    double totalIndex = 0.;

    for( size_t i = 0; i < singularities.size(); i++ )
    {
        if( singularities[i].index > 0 )
            positiveCount++;
        else
            negativeCount++;
        totalIndex += singularities[i].index;

        if( verbose )
        {
            std::cout << "  Singularity " << i << ":\n";
            std::cout << "    Face index: " << singularities[i].faceIndex << "\n";
            std::cout << "    Index: " << singularities[i].index << "\n";
            std::cout << "    Position: (" << singularities[i].x << ", "
                      << singularities[i].y << ", " << singularities[i].z << ")\n";
        }
    }

    std::cout << "\nStatistics:\n";
    std::cout << "  Positive (+1): " << positiveCount << "\n";
    std::cout << "  Negative (-1): " << negativeCount << "\n";
    std::cout << "  Total index: " << totalIndex << "\n";

    double eulerCharacteristic = mesh.vertices.size() - mesh.edges.size() + mesh.faces.size();
    std::cout << "\nTopology:\n";
    std::cout << "  Euler characteristic: " << eulerCharacteristic << "\n";
    std::cout << "  Expected total index (for genus 0): "
              << (int)(eulerCharacteristic / 2) << "\n";

    int genus = (int)(2 - eulerCharacteristic) / 2;
    std::cout << "  Genus: " << genus << "\n";

    if( outputPath.empty() )
    {
        outputPath = inputPath.substr( 0, inputPath.find_last_of( '.' ) ) + ".singularities";
    }

    std::ofstream out( outputPath.c_str() );
    if( !out.is_open() )
    {
        std::cerr << "Error: Could not write to " << outputPath << std::endl;
        return 1;
    }

    out << "# Singularities Data\n";
    out << "# Total: " << singularities.size() << "\n";
    out << "# Format: face_index index x y z\n";
    out << "\n";

    for( size_t i = 0; i < singularities.size(); i++ )
    {
        out << singularities[i].faceIndex << " "
            << singularities[i].index << " "
            << singularities[i].x << " "
            << singularities[i].y << " "
            << singularities[i].z << "\n";
    }

    out.close();
    std::cout << "\nSingularity data written to " << outputPath << std::endl;

    return 0;
}