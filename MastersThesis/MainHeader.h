#pragma once

#include <iostream>
#include <memory>
#include <thread>

#include <LoggersHeader.h>      /// ??
#include <Solvers.h>


//#include "Logger/FileLogger.h"

#include "IO/InputBuffer/GeneralBufferHeader.h"
#include "IO/Reader/GeneralReaderHeader.h"
#include "Mesh/Builder/GeneralBuilderHeader.h"
#include "IO/Writer/MeshWriter.h"
#include "FEM/FEM2D.h"
#include "FEM/FEM3D.h"
//#include "Solver/Solvers.h"
#include "FolderManager/FolderManager.h"
#include "Tasks/DirectTask.h"
#include "Tasks/GeometryInverseTask.h"
#include "Tasks/PhysicsInverseTask.h"
#include "IO/Writer/MeasureWriter.h"

const std::string kProblemInfoPath = "\\Data\\Input\\ProblemInfo.txt";
const std::string kInputAreaPath = "\\Data\\Input\\InputArea.txt";
const std::string kTimeMeshPath = "\\Data\\Input\\TimeMesh.txt";

void read_buffers(DirectTaskInfoBuffer& eib, TimeBuffer& tb, AreaBuffer2D& ab, 
                  std::vector<AreaBuffer3D>& anb, std::vector<Receiver>& receivers);

void read_buffer(InverseTaskInfoBuffer& iib);

void clean_writable_directories();

void set_pardiso_iparam(MKL_INT* a);
void set_pardiso_Artyom_iparam(MKL_INT* a);
void set_pardiso_100000_iparam(MKL_INT* a);
