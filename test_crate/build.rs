use std::path::{Path, PathBuf};
use std::{env, fs};

use anyhow::{Context, Result, anyhow};
use serde::Deserialize;

const INCLUDE_DIR: &str = "../system/include";

fn main() -> Result<()> {
    generate_bindings()?;

    let build_dir = path_from_env("UBX_BUILD_DIR")?;
    println!(
        "cargo:warning=Linking with static libraries from {}",
        build_dir.display()
    );
    println!("cargo:rustc-link-search=native={}/lib", build_dir.display());
    println!("cargo:rustc-link-lib=static=ubx_linux");

    let crate_dir = path_from_env("CARGO_MANIFEST_DIR")?;
    let out_dir = path_from_env("OUT_DIR")?;

    // Determine the cargo target directory and initialize the path to store the exported headers.
    let header_out_dir = out_dir.join("../../ubx-export/include/ota/lib.h");
    
    // Generate Rust FFI bindings.
    generate_rust_bindings(&crate_dir, &header_out_dir)?;

    println!("cargo:rerun-if-changed=build.rs");
    println!("cargo:rerun-if-changed=always-run");
    return Ok(());
}

/// Generate a C header from the given rust crate and place them in `out_path`.
fn generate_rust_bindings(crate_dir: &Path, out_path: &Path) -> Result<()> {
    let cbindgen_config = cbindgen::Config::from_file("./cbindgen.toml").map_err(|e| anyhow!(e))?;
    cbindgen::Builder::new()
        .with_language(cbindgen::Language::C)
        .with_crate(crate_dir)
        .with_config(cbindgen_config)
        .generate()?
        .write_to_file(out_path);
    Ok(())
}

fn path_from_env(var: &'static str) -> Result<PathBuf> {
    let path = PathBuf::from(env::var(var).with_context(|| format!("{var} not found"))?);
    Ok(path)
}

/// Recursively walk through a directory and collect all files.
fn walk_dir(dir: PathBuf) -> Result<Vec<PathBuf>> {
    let mut files = Vec::new();
    let mut dirs = vec![dir];
    while let Some(dir) = dirs.pop() {
        if !dir.is_dir() {
            return Err(anyhow!("{} is not a directory", dir.display()));
        }
        for entry in fs::read_dir(dir)? {
            let path = entry?.path();
            if path.is_dir() {
                dirs.push(path);
            } else {
                files.push(path);
            }
        }
    }
    Ok(files)
}

/// Filter a list of files by name based on a prefix and suffix.
fn filter_files(files: Vec<PathBuf>, prefix: Option<&str>, suffix: Option<&str>) -> Vec<PathBuf> {
    let prefix = prefix.unwrap_or("");
    let suffix = suffix.unwrap_or("");
    files
        .into_iter()
        .filter(|path| {
            path.file_name()
                .and_then(|name| name.to_str())
                .is_some_and(|name| name.starts_with(prefix) && name.ends_with(suffix))
        })
        .collect()
}

/// Generate Rust files for each bindings header file in the Zephyr bindings directory.
fn generate_bindings() -> Result<()> {
    let ubx_bindings_dir = path_from_env("UBX_BINDINGS_DIR")?;
    let compile_commands = CmakeCompileCommands::from_env()?;
    let c_src_paths = filter_files(walk_dir(ubx_bindings_dir)?, Some("ubx_"), Some(".c"));
    for c_src_path in c_src_paths {
        let c_src_path = fs::canonicalize(c_src_path)?;
        if let Some(build_command) = compile_commands.get_build_command(&c_src_path) {
            build_command.generate_binding()?;
        }
    }
    Ok(())
}

/// Represents a parsed compile_commands.json file.
#[derive(Debug, Clone, Deserialize)]
struct CmakeCompileCommands {
    commands: Vec<CompileCommand>,
}

impl CmakeCompileCommands {
    /// Parse a compile_commands.json file from a given environment variable
    /// specified Zephyr build directory.
    fn from_env() -> Result<Self> {
        let build_dir = path_from_env("UBX_BUILD_DIR")?;
        let compile_commands_file = fs::File::open(build_dir.join("compile_commands.json"))
            .with_context(|| "cannot find compile_commands.json")?;
        let commands = serde_json::from_reader(compile_commands_file)
            .with_context(|| "cannot parse compile_commands.json")?;
        Ok(CmakeCompileCommands { commands })
    }

    /// Get a specific C build command from a given header file path.
    fn get_build_command(&self, c_src_path: &Path) -> Option<BuildCommand> {
        let source_file = c_src_path.display().to_string();
        let compile_command = self
            .commands
            .iter()
            .find(|entry| entry.file.contains(&source_file))?;

        let mut fragments = compile_command.command.split_whitespace();
        let compiler = fragments.next()?.to_owned();
        let mut defines = Vec::new();
        let mut includes = Vec::new();
        let mut sysroot = Vec::new();
        for fragment in fragments {
            if fragment.starts_with("-I") {
                includes.push(fragment.to_owned());
            } else if fragment.starts_with("-D") {
                defines.push(fragment.to_owned());
            } else if fragment.starts_with("--sysroot=") {
                sysroot.push(fragment.to_owned());
            }
        }

        let include_path = fs::canonicalize(PathBuf::from(INCLUDE_DIR)).ok()?;
        let file_name = include_path.join(c_src_path.file_name()?.to_str()?.replace(".c", ".h"));
        Some(BuildCommand::new(
            defines, includes, sysroot, compiler, file_name,
        ))
    }
}

/// Represents a single C compile command from the compile_commands.json file.
#[derive(Debug, Clone, Deserialize)]
struct CompileCommand {
    command: String,
    file: String,
}

/// Represents the parsed compile information for Zephyr source file.
#[derive(Debug)]
struct BuildCommand {
    defines: Vec<String>,
    includes: Vec<String>,
    sysroot: Vec<String>,
    #[allow(unused)]
    compiler: String,
    file_name: PathBuf,
}

impl BuildCommand {
    fn new(
        defines: Vec<String>,
        includes: Vec<String>,
        sysroot: Vec<String>,
        compiler: String,
        file_name: PathBuf,
    ) -> Self {
        BuildCommand {
            defines,
            includes,
            sysroot,
            compiler,
            file_name,
        }
    }

    /// Generate FFI bindings for a Zephyr source file and place the resulting Rust file
    /// in the OUT_DIR.
    fn generate_binding(&self) -> Result<()> {
        let out_dir = path_from_env("OUT_DIR")?;
        let stem = self.file_name.file_stem().unwrap().to_str().unwrap();
        bindgen::Builder::default()
            .header(self.file_name.display().to_string())
            .clang_args(self.includes.iter())
            .clang_args(self.defines.iter())
            .clang_args(self.sysroot.iter())
            .allowlist_var("UBX_.*")
            .allowlist_function("ubx_.*")
            .derive_default(true)
            .use_core()
            .parse_callbacks(Box::new(bindgen::CargoCallbacks::new()))
            .generate()?
            .write_to_file(out_dir.join(format!("{stem}.rs")))?;
        Ok(())
    }
}
