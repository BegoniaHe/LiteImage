#!/bin/bash

mkdir -p build && cd build

cmake ..
cmake --build .

./basic_usage
./convolution_demo
./edge_detection_demo
./affine_transform_demo

./test_image
./test_io
./test_transforms
./test_filters