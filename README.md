# aoc_25 - C++ Bazel Workspace

This repository is scaffolded as a Bazel workspace with 25 packages named `day_01`..`day_25`.

Build and run a specific day with Bazel, e.g.:

```
bazel build //day_01:day_01
bazel run //day_01:day_01
```

Each `day_xx` package contains a simple `main.cpp` and a `BUILD` file defining a `cc_binary` named `day_xx`.
