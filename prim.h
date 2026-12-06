#pragma once
#include "Graph.h"
#include "StepLog.h"
#include "Results.h"
bool runPrim(const Graph& g, int startVertex, MSTResult& result, StepLog& log);
