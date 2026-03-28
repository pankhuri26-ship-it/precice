# Design Proposal: Configuration AST (Issue #982)

## Problem
The current configuration pipeline parses XML and constructs runtime
objects in a single pass. This makes it impossible to:
- Validate cross-references before object construction
- Report errors with source locations (file + line number)
- Enforce a consistent ordering of configuration elements

## Proposed Solution
Introduce a two-stage pipeline:

**Stage 1 — Build AST**
Walk the libxml2 xmlNode tree and populate typed C++ structs
(ConfigurationAST). Each node records its source location.

**Stage 2 — Construct Objects**
A separate ConfigConstructor traverses the AST in a well-defined
order and builds all runtime objects.

## Open Questions for Mentors
1. Should ConfigNode use inheritance or composition for SourceLocation?
2. Should the AST builder be a separate class or part of XMLTag?
3. Is it acceptable to break this into incremental PRs per subsystem?