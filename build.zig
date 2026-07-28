const std = @import("std");

pub fn build(b: *std.Build) !void {
    const target = b.standardTargetOptions(.{});
    const optimize = b.standardOptimizeOption(.{});

    const io = b.graph.io;
    const alloc = b.allocator;

    const exe_mod = b.createModule(.{
        .target = target,
        .optimize = optimize,
    });

    const exe = b.addExecutable(.{
        .name = "pic64vm",
        .root_module = exe_mod,
    });

    var cpp_files: std.ArrayList([]const u8) = .empty;
    var dir = try b.build_root.handle.openDir(io, "src", .{ .iterate = true });
    defer dir.close(io);

    var walker = try dir.walk(alloc);
    defer walker.deinit();

    while (try walker.next(io)) |entry| {
        if (entry.kind == .file and std.mem.endsWith(u8, entry.path, ".cpp")) {
            // NB: we need to allocate, since entry is only valid during this iteration
            const file_path = try alloc.dupe(u8, entry.path);
            try cpp_files.append(alloc, file_path);
        }
    }

    exe_mod.addCSourceFiles(.{
        .root = b.path("src"),
        .files = cpp_files.items,
        .flags = &.{"-std=c++20"},
    });
    exe_mod.addIncludePath(b.path("src"));
    exe_mod.link_libcpp = true;

    b.installArtifact(exe);

    const run_exe = b.addRunArtifact(exe);

    const run = b.step("run", "Build and run pic64vm");
    run.dependOn(&run_exe.step);

    // makes sure to recompile when anything in src changes, which will thus also
    // recompile when new files are added, no longer just on the cpp_files list
    try run.addWatchInput(b.path("src"));
}
