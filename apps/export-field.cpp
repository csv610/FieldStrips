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
    std::cerr << "  --scale N         Vector scale factor (default: 0.1)" << std::endl;
    std::cerr << "  --density N      Vertex sampling density (0-1, default: 1.0)" << std::endl;
    std::cerr << "  --format fmt      Output format: obj, vtk, field (default: obj)" << std::endl;
    std::cerr << "  --curvature       Use curvature-aligned field" << std::endl;
    std::cerr << "  --output FILE     Output file (default: <input>_field.obj)" << std::endl;
    std::cerr << "  --singularities   Include singularity markers" << std::endl;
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
    std::string format = "obj";
    int fieldDegree = 2;
    double scale = 0.1;
    double density = 1.0;
    bool useCurvature = false;
    bool includeSingularities = false;

    for( int i = 2; i < argc; i++ )
    {
        std::string arg = argv[i];
        if( arg == "--degree" && i + 1 < argc )
        {
            fieldDegree = std::atoi( argv[++i] );
        }
        else if( arg == "--scale" && i + 1 < argc )
        {
            scale = std::atof( argv[++i] );
        }
        else if( arg == "--density" && i + 1 < argc )
        {
            density = std::atof( argv[++i] );
        }
        else if( arg == "--format" && i + 1 < argc )
        {
            format = argv[++i];
        }
        else if( arg == "--curvature" )
        {
            useCurvature = true;
        }
        else if( arg == "--singularities" )
        {
            includeSingularities = true;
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
        std::cout << "Computing globally smoothest direction field..." << std::endl;
        mesh.computeSmoothestSection();
    }

    if( includeSingularities )
    {
        std::cout << "Extracting singularities..." << std::endl;
        mesh.extractSingularities();
    }

    if( outputPath.empty() )
    {
        std::string base = inputPath.substr( 0, inputPath.find_last_of( '.' ) );
        if( format == "obj" )
            outputPath = base + "_field.obj";
        else if( format == "vtk" )
            outputPath = base + "_field.vtk";
        else
            outputPath = base + "_field.dat";
    }

    std::cout << "Exporting field to " << outputPath << " (format: " << format << ")..." << std::endl;

    if( format == "obj" )
    {
        std::ofstream out( outputPath.c_str() );
        if( !out.is_open() )
        {
            std::cerr << "Error: Could not write to " << outputPath << std::endl;
            return 1;
        }

        out << "# Direction Field Export\n";
        out << "# Input: " << inputPath << "\n";
        out << "# Degree: " << fieldDegree << "\n";
        out << "# Scale: " << scale << "\n";
        out << "# Vertices: " << mesh.vertices.size() << "\n";
        out << "\n";

        int vectorCount = 0;
        int vertexIndex = 1;

        for( VertexCIter v = mesh.vertices.begin(); v != mesh.vertices.end(); v++ )
        {
            if( density < 1.0 && (rand() % 100) > density * 100 )
                continue;

            Vector p = v->position;
            DDG::Complex dir = v->directionField;
            double theta = dir.arg();

            Vector tangent;
            Vector normal = v->normal();

            Vector u = cross( normal, Vector( 0, 0, 1 ) );
            if( u.norm() < 1e-6 )
                u = cross( normal, Vector( 0, 1, 0 ) );
            u = u.unit();

            Vector v2 = cross( normal, u ).unit();

            tangent = u * std::cos( theta ) + v2 * std::sin( theta );
            tangent = tangent.unit() * scale;

            out << "v " << p.x << " " << p.y << " " << p.z << "\n";
            out << "v " << p.x + tangent.x << " " << p.y + tangent.y << " " << p.z + tangent.z << "\n";

            out << "l " << vertexIndex << " " << vertexIndex + 1 << "\n";

            vertexIndex += 2;
            vectorCount++;
        }

        out.close();
        std::cout << "Exported " << vectorCount << " vectors to OBJ." << std::endl;
    }
    else if( format == "vtk" )
    {
        std::ofstream out( outputPath.c_str() );
        if( !out.is_open() )
        {
            std::cerr << "Error: Could not write to " << outputPath << std::endl;
            return 1;
        }

        out << "# vtk DataFile Version 3.0\n";
        out << "Direction Field Export\n";
        out << "ASCII\n";
        out << "DATASET POLYDATA\n";

        int vectorCount = 0;
        std::vector<Vector> points;
        std::vector<int> lines;

        for( VertexCIter v = mesh.vertices.begin(); v != mesh.vertices.end(); v++ )
        {
            if( density < 1.0 && (rand() % 100) > density * 100 )
                continue;

            Vector p = v->position;
            DDG::Complex dir = v->directionField;
            double theta = dir.arg();

            Vector normal = v->normal();
            Vector u = cross( normal, Vector( 0, 0, 1 ) );
            if( u.norm() < 1e-6 )
                u = cross( normal, Vector( 0, 1, 0 ) );
            u = u.unit();
            Vector v2 = cross( normal, u ).unit();

            Vector tangent = u * std::cos( theta ) + v2 * std::sin( theta );
            tangent = tangent.unit() * scale;

            points.push_back( p );
            points.push_back( p + tangent );
            vectorCount++;
        }

        out << "POINTS " << points.size() << " double\n";
        for( size_t i = 0; i < points.size(); i++ )
        {
            out << points[i].x << " " << points[i].y << " " << points[i].z << "\n";
        }

        out << "LINES " << vectorCount << " " << vectorCount * 3 << "\n";
        for( int i = 0; i < vectorCount; i++ )
        {
            out << "2 " << i * 2 << " " << i * 2 + 1 << "\n";
        }

        out.close();
        std::cout << "Exported " << vectorCount << " vectors to VTK." << std::endl;
    }
    else
    {
        std::ofstream out( outputPath.c_str() );
        if( !out.is_open() )
        {
            std::cerr << "Error: Could not write to " << outputPath << std::endl;
            return 1;
        }

        out << "# Direction Field Data\n";
        out << "# Vertices: " << mesh.vertices.size() << "\n";
        out << "# Format: x y z nx ny nz dir_x dir_y dir_z\n";
        out << "\n";

        for( VertexCIter v = mesh.vertices.begin(); v != mesh.vertices.end(); v++ )
        {
            if( density < 1.0 && (rand() % 100) > density * 100 )
                continue;

            Vector p = v->position;
            Vector n = v->normal();
            DDG::Complex dir = v->directionField;
            double theta = dir.arg();

            Vector u = cross( n, Vector( 0, 0, 1 ) );
            if( u.norm() < 1e-6 )
                u = cross( n, Vector( 0, 1, 0 ) );
            u = u.unit();
            Vector v2 = cross( n, u ).unit();

            Vector tangent = u * std::cos( theta ) + v2 * std::sin( theta );

            out << p.x << " " << p.y << " " << p.z << " "
                << n.x << " " << n.y << " " << n.z << " "
                << tangent.x << " " << tangent.y << " " << tangent.z << "\n";
        }

        out.close();
        std::cout << "Exported to field format." << std::endl;
    }

    return 0;
}