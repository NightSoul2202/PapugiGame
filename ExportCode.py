from pathlib import Path

# Папки та окремі файли, які треба експортувати (відносно кореня проєкту)
TARGET_DIRS = ["Source"]
EXTRA_FILES = ["Config/DefaultGameplayTags.ini"]

# Розширення файлів, які потраплять у дамп
ALLOWED_EXTENSIONS = {".h", ".cpp", ".cs", ".ini"}

OUTPUT_FILE = "source_dump.txt"


def export_project_code() -> None:
    root = Path(__file__).resolve().parent
    files_to_export: list[Path] = []

    for dir_name in TARGET_DIRS:
        target_path = root / dir_name
        if target_path.exists():
            for path in target_path.rglob("*"):
                if path.is_file() and path.suffix.lower() in ALLOWED_EXTENSIONS:
                    files_to_export.append(path)

    for rel_file in EXTRA_FILES:
        file_path = root / rel_file
        if file_path.is_file():
            files_to_export.append(file_path)

    # Сортуємо за шляхом для чистої структури
    files_to_export.sort(key=lambda p: p.relative_to(root).as_posix().lower())

    output_path = root / OUTPUT_FILE
    with output_path.open("w", encoding="utf-8") as out:
        out.write(f"PROJECT: {root.name}\n")
        out.write(f"TOTAL FILES: {len(files_to_export)}\n\n")

        for file_path in files_to_export:
            rel_path = file_path.relative_to(root).as_posix()
            content = file_path.read_text(encoding="utf-8", errors="replace").strip()

            out.write("=" * 80 + "\n")
            out.write(f"FILE: {file_path.name}\n")
            out.write(f"PATH: {rel_path}\n")
            out.write("=" * 80 + "\n")
            out.write(content + "\n\n")

    size_kb = output_path.stat().st_size / 1024
    print(f"Готово! Експортовано {len(files_to_export)} файлів у {OUTPUT_FILE} ({size_kb:.1f} KB).")


if __name__ == "__main__":
    export_project_code()