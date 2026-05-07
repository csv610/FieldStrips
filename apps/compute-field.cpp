#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>
#include "Mesh.h"
#include "MeshIO.h"

using namespace DDG;

void printUsage( const char* progName )
{
    std::cerr << "Usage: " << progName << " <input.obj> [options]" << std::endl;
    std::cerr << "Options:" << std::endl;
    std::cerr << "  --curvature   Use curvature-aligned initial field" << std::endl;
    std::cerr << "  --degree N    Field degree (default: 2)" << std::endl;
    std::cerr << "  --output FILE Output field data to FILE" << std::endl;
}

int main( int argc, char** argv )
{
    if( argc < 2 )
    {
        printUsage( argv[0] );
        return 1;
    }

    std::string inputPath = argv[1];
    std::string outputPath = "";
    bool useCurvature = false;
    int fieldDegree = 2;

    for( int i = 2; i < argc; i++ )
    {
        std::string arg = argv[i];
        if( arg == "--curvature" )
        {
            useCurvature = true;
        }
        else if( arg == "--degree" && i + 1 < argc )
        {
            fieldDegree = std::atoi( argv[++i] );
        }
        else if( arg == "--output" && i + 1 < argc )
        {
            outputPath = argv[++i];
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

    if( useCurvature )
    {
        std::cout << "Computing curvature-aligned direction field..." << std::endl;
        mesh.computeCurvatureAlignedSection();
    }
    else
    {
        std::cout << "Computing globally smoothest direction field (degree "
                  << fieldDegree << ")..." << std::endl;
        mesh.computeSmoothestSection();
    }

    std::cout << "Field computed." << std::endl;

    if( outputPath.empty() )
    {
        outputPath = inputPath.substr( 0, inputPath.find_last_of( '.' ) ) + ".field";
    }

    std::ofstream out( outputPath.c_str() );
    if( !out.is_open() )
    {
        std::cerr << "Error: Could not write to " << outputPath << std::endl;
        return 1;
    }

    out << "# Direction Field Data\n";
    out << "# Degree: " << fieldDegree << "\n";
    out << "# Vertices: " << mesh.vertices.size() << "\n";
    out << "\n";

    for( VertexCIter v = mesh.vertices.begin(); v != mesh.vertices.end(); v++ )
    {
        DDG::Complex dir = v->directionField;
        double theta = dir.arg();
        double magnitude = dir.norm();
        out << v->index << " " << theta << " " << magnitude << "\n";
    }

    out.close();
    std::cout << "Field data written to " << outputPath << std::endl;

    double minAngle = 0., maxAngle = 0., avgAngle = 0.;
    int count = 0;
    for( VertexCIter v = mesh.vertices.begin(); v != mesh.vertices.end(); v++ )
    {
        double theta = v->directionField.arg();
        if( v == mesh.vertices.begin() )
        {
            minAngle = maxAngle = theta;
        }
        else
        {
            if( theta < minAngle ) minAngle = theta;
            if( theta > maxAngle ) maxAngle = theta;
        }
        avgAngle += theta;
        count++;
    }
    avgAngle /= count;

    std::cout << "\nField Statistics:\n";
    std::cout << "  Angle range: [" << minAngle << ", " << maxAngle << "] rad\n";
    std::cout << "  Average angle: " << avgAngle << " rad\n";
    std::cout << "  Degree: " << fieldDegree << "\n";

    return 0;
}