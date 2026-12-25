const std = @import("std");

pub fn build(b: *std.Build) void {
    const target = b.standardTargetOptions(.{});
    const optimize = b.standardOptimizeOption(.{});

    const mod = b.createModule(.{
        .target = target,
        .optimize = optimize,
        .link_libcpp = true,
    });

    mod.addIncludePath(b.path("include"));

    mod.addCSourceFiles(.{
        .root = b.path("src"),
        .files = &.{
            "main.cpp",
            "shell.cpp",
            "utils.cpp",
            "sys.cpp",
        },
        .flags = &.{
            "-std=c++17",
            "-Wall",
            "-Wextra",
        },
    });

    const exe = b.addExecutable(.{
        .name = "shell",
        .root_module = mod,
    });

    b.installArtifact(exe);

    const run_cmd = b.addRunArtifact(exe);
    run_cmd.step.dependOn(b.getInstallStep());
    run_cmd.addPassthruArgs();

    const run_step = b.step("run", "Run the C++ application");
    run_step.dependOn(&run_cmd.step);
}
