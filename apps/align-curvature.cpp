#include <iostream>
#include <fstream>
#include <string>
#include <cmath>
#include "Mesh.h"
#include "MeshIO.h"

using namespace DDG;

void printUsage( const char* progName )
{
    std::cerr << "Usage: " << progName << " <input.obj> [options]" << std::endl;
    std::cerr << "Options:" << std::endl;
    std::cerr << "  --degree N        Field degree (default: 2)" << std::endl;
    std::cerr << "  --strength N      Alignment strength (0-1, default: 1.0)" << std::endl;
    std::cerr << "  --output FILE     Output field data to FILE" << std::endl;
    std::cerr << "  --compare         Compare smooth vs curvature-aligned fields" << std::endl;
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
    int fieldDegree = 2;
    double strength = 1.0;
    bool compare = false;

    for( int i = 2; i < argc; i++ )
    {
        std::string arg = argv[i];
        if( arg == "--degree" && i + 1 < argc )
        {
            fieldDegree = std::atoi( argv[++i] );
        }
        else if( arg == "--strength" && i + 1 < argc )
        {
            strength = std::atof( argv[++i] );
        }
        else if( arg == "--output" && i + 1 < argc )
        {
            outputPath = argv[++i];
        }
        else if( arg == "--compare" )
        {
            compare = true;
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

    if( compare )
    {
        std::cout << "\n=== Computing smoothest field ===" << std::endl;
        mesh.computeSmoothestSection();

        double smoothSum = 0.;
        for( VertexCIter v = mesh.vertices.begin(); v != mesh.vertices.end(); v++ )
        {
            smoothSum += v->directionField.norm();
        }
        double smoothAvgMag = smoothSum / mesh.vertices.size();
        std::cout << "Average magnitude (smoothest): " << smoothAvgMag << std::endl;

        std::cout << "\n=== Computing curvature-aligned field ===" << std::endl;
    }

    std::cout << "Computing curvature-aligned direction field (strength: "
              << strength << ")..." << std::endl;
    mesh.computeCurvatureAlignedSection();

    double alignSum = 0.;
    double dotSum = 0.;
    int count = 0;

    for( VertexCIter v = mesh.vertices.begin(); v != mesh.vertices.end(); v++ )
    {
        alignSum += v->directionField.norm();

        DDG::Complex principal = v->principalDirection();
        DDG::Complex dir = v->directionField;
        double angleDiff = std::abs( dir.arg() - principal.arg() );
        while( angleDiff > M_PI ) angleDiff = 2*M_PI - angleDiff;

        dotSum += std::cos( 2 * angleDiff );
        count++;
    }

    double avgMag = alignSum / mesh.vertices.size();
    double avgAlignment = dotSum / count;

    std::cout << "\n=== Curvature Alignment Results ===" << std::endl;
    std::cout << "Average field magnitude: " << avgMag << std::endl;
    std::cout << "Average alignment (cos 2*theta): " << avgAlignment << std::endl;
    std::cout << "  (1.0 = perfect alignment, 0 = random)" << std::endl;

    double minAngle = 0., maxAngle = 0., avgAngle = 0.;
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
    }
    avgAngle /= mesh.vertices.size();

    std::cout << "\nField angle statistics:\n";
    std::cout << "  Min: " << minAngle << " rad (" << minAngle * 180 / M_PI << " deg)\n";
    std::cout << "  Max: " << maxAngle << " rad (" << maxAngle * 180 / M_PI << " deg)\n";
    std::cout << "  Avg: " << avgAngle << " rad (" << avgAngle * 180 / M_PI << " deg)\n";

    mesh.extractSingularities();
    int singularityCount = 0;
    for( FaceCIter f = mesh.faces.begin(); f != mesh.faces.end(); f++ )
    {
        if( f->isBoundary() ) continue;
        double k = f->fieldIndex( fieldDegree );
        if( k != 0 ) singularityCount++;
    }

    std::cout << "\nSingularities: " << singularityCount << std::endl;

    if( outputPath.empty() )
    {
        outputPath = inputPath.substr( 0, inputPath.find_last_of( '.' ) ) + ".curvature_field";
    }

    std::ofstream out( outputPath.c_str() );
    if( !out.is_open() )
    {
        std::cerr << "Error: Could not write to " << outputPath << std::endl;
        return 1;
    }

    out << "# Curvature-Aligned Direction Field Data\n";
    out << "# Degree: " << fieldDegree << "\n";
    out << "# Vertices: " << mesh.vertices.size() << "\n";
    out << "# Alignment strength: " << strength << "\n";
    out << "# Average alignment: " << avgAlignment << "\n";
    out << "\n";

    for( VertexCIter v = mesh.vertices.begin(); v != mesh.vertices.end(); v++ )
    {
        DDG::Complex dir = v->directionField;
        DDG::Complex principal = v->principalDirection();
        out << v->index << " "
            << dir.arg() << " "
            << dir.norm() << " "
            << principal.re << " " << principal.im << "\n";
    }

    out.close();
    std::cout << "\nField data written to " << outputPath << std::endl;

    return 0;
}