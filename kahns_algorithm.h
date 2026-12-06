#pragma once
#include "Graph.h"
#include "StepLog.h"
#include "Results.h"

bool runKahn(const Graph& g, TopoResult& result, StepLog& log);
