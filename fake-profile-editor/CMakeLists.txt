cmake_minimum_required(VERSION 3.13)

project(FakeProfileEditor)

find_package(Geode CONFIG REQUIRED)

add_geode_mod(
    FakeProfileEditor
    SOURCES src/main.cpp
)