#!/bin/bash

bazel query "deps(//src:main)" --output graph --notool_deps > graph.dot
dot -Tpng -Ograph.png graph.dot
xdg-open graph.dot.png
rm graph.dot
