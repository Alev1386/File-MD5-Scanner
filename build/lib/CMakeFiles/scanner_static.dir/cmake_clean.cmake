file(REMOVE_RECURSE
  "libscanner_static.a"
  "libscanner_static.pdb"
)

# Per-language clean rules from dependency scanning.
foreach(lang CXX)
  include(CMakeFiles/scanner_static.dir/cmake_clean_${lang}.cmake OPTIONAL)
endforeach()
