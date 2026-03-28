#pragma once
#include <string>
#include <vector>

namespace precice::config {

/// Holds the source location of a configuration element in the XML file.
/// To be populated during parsing and attached to every AST node.
struct SourceLocation {
  std::string filename;
  int line   = -1;
  int column = -1;
};

/// Base class for all configuration AST nodes.
/// Every node knows where in the XML file it came from.
struct ConfigNode {
  SourceLocation location;
};

/// Represents a <data:scalar> or <data:vector> element.
struct DataConfig : ConfigNode {
  std::string name;
  int dimensions = 1; // 1 = scalar, >1 = vector
};

/// Represents a <mesh> element and its <use-data> children.
struct MeshConfig : ConfigNode {
  std::string              name;
  int                      dimensions = -1;
  std::vector<std::string> usedData;   // names of referenced data
};

/// Top-level container — the full configuration AST.
struct ConfigurationAST {
  std::vector<DataConfig> data;
  std::vector<MeshConfig> meshes;
  // participants, mappings, coupling schemes to follow in later milestones
};

} // namespace precice::config