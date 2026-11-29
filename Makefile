CXX      := g++
AR       := ar
WINDRES  := windres
DLLTOOL  := dlltool

INCLUDES := -Iinclude \
            -Ilib_src/rift_core/include \
            -Ilib_src/rift_hash_fast/include \
            -Ilib_src/rift_hash_crypto/include \
            -Ilib_src/rift_hex/include \
            -Ilib_src/rift_str/include \
            -Ilib_src/rift_time/include \
            -Ilib_src/rift_cfg/include \
            -Ilib_src/rift_audit/include \
            -Ilib_src/rift_xml/include \
            -Ilib_src/rift_yaml/include \
            -Ilib_src/rift_toml/include \
            -Ilib_src/rift_b64/include \
            -Ilib_src/rift_db/include

CXXFLAGS := -std=c++17 -O2 -Wall -Wextra $(INCLUDES)

LIBS_COMMON := -Llib -lrift_core -lrift_db -lrift_hash_fast -lrift_hash_crypto -lrift_b64 -lrift_xml -lrift_yaml -lrift_toml -lrift_cfg -lrift_str -lrift_hex -lrift_time -lrift_audit
GUI_LD      := $(LIBS_COMMON) -lcomdlg32 -lshell32 -lole32 -lgdi32 -luser32 -mwindows -static-libgcc -static-libstdc++
CLI_LD      := $(LIBS_COMMON) -static-libgcc -static-libstdc++
BASH_LD     := $(LIBS_COMMON) -lshell32 -lgdi32 -luser32 -mwindows -static-libgcc -static-libstdc++
UNINST_LD   := -lshell32 -luser32 -ladvapi32 -mwindows -static-libgcc -static-libstdc++

ICON_GEN_SRC := tools/gen_icon.cpp
ICON_GEN_BIN := build/gen_icon.exe
ICON_FILE    := res/icons/rifit.ico

CORE_SRC := lib_src/rift_core/src/rift_core.cpp
CORE_OBJ := build/obj/core/rift_core.o
CORE_LIB := lib/librift_core.a

DB_SRC := lib_src/rift_db/src/rift_db.cpp
DB_OBJ := build/obj/db/rift_db.o
DB_LIB := lib/librift_db.a

FAST_SRC := lib_src/rift_hash_fast/src/crc32.cpp
FAST_OBJ := build/obj/fast/crc32.o
FAST_LIB := lib/librift_hash_fast.a

HEX_SRC := lib_src/rift_hex/src/rift_hex.cpp
HEX_OBJ := build/obj/hex/rift_hex.o
HEX_LIB := lib/librift_hex.a

STR_SRC := lib_src/rift_str/src/rift_str.cpp
STR_OBJ := build/obj/str/rift_str.o
STR_LIB := lib/librift_str.a

TIME_SRC := lib_src/rift_time/src/rift_time.cpp
TIME_OBJ := build/obj/time/rift_time.o
TIME_LIB := lib/librift_time.a

CFG_SRC := lib_src/rift_cfg/src/rift_cfg.cpp
CFG_OBJ := build/obj/cfg/rift_cfg.o
CFG_LIB := lib/librift_cfg.a

XML_SRC := lib_src/rift_xml/src/rift_xml.cpp
XML_OBJ := build/obj/xml/rift_xml.o
XML_LIB := lib/librift_xml.a

YAML_SRC := lib_src/rift_yaml/src/rift_yaml.cpp
YAML_OBJ := build/obj/yaml/rift_yaml.o
YAML_LIB := lib/librift_yaml.a

TOML_SRC := lib_src/rift_toml/src/rift_toml.cpp
TOML_OBJ := build/obj/toml/rift_toml.o
TOML_LIB := lib/librift_toml.a

DLL_RC := res/dll.rc

CRYPTO_SRC     := lib_src/rift_hash_crypto/src/crypto_digest.cpp
CRYPTO_OBJ     := build/obj/crypto/crypto_digest.o
CRYPTO_RCO     := build/res/dll_crypto.o
CRYPTO_DLL     := lib/librift_hash_crypto.dll
CRYPTO_BIN_DLL := bin/librift_hash_crypto.dll
CRYPTO_IMPL    := lib/librift_hash_crypto.dll.a
CRYPTO_COFF    := lib/librift_hash_crypto.lib
CRYPTO_DEF     := build/obj/crypto/rift_hash_crypto.def

AUDIT_SRC     := lib_src/rift_audit/src/rift_audit.cpp
AUDIT_OBJ     := build/obj/audit/rift_audit.o
AUDIT_RCO     := build/res/dll_audit.o
AUDIT_DLL     := lib/librift_audit.dll
AUDIT_BIN_DLL := bin/librift_audit.dll
AUDIT_IMPL    := lib/librift_audit.dll.a
AUDIT_COFF    := lib/librift_audit.lib
AUDIT_DEF     := build/obj/audit/rift_audit.def

B64_SRC     := lib_src/rift_b64/src/rift_b64.cpp
B64_OBJ     := build/obj/b64/rift_b64.o
B64_RCO     := build/res/dll_b64.o
B64_DLL     := lib/librift_b64.dll
B64_BIN_DLL := bin/librift_b64.dll
B64_IMPL    := lib/librift_b64.dll.a
B64_COFF    := lib/librift_b64.lib
B64_DEF     := build/obj/b64/rift_b64.def

IO_SRC   := src/io/file_hasher.cpp
IO_OBJ   := build/obj/io/file_hasher.o

OUT_SRC  := src/output/report_io.cpp
OUT_OBJ  := build/obj/output/report_io.o

UI_SRC   := src/ui/main_window.cpp
UI_OBJ   := build/obj/ui/main_window.o

APP_SRC  := src/main.cpp
APP_OBJ  := build/obj/app/main.o

CLI_SRC  := src/cli/cli_main.cpp
CLI_OBJ  := build/obj/cli/cli_main.o

CMD_SRC  := src/cmd/cmd_main.cpp
CMD_OBJ  := build/obj/cmd/cmd_main.o

BASH_SRCS := src/bash/bash_main.cpp src/bash/bash_shell.cpp src/bash/bash_commands.cpp
BASH_OBJS := build/obj/bash/bash_main.o build/obj/bash/bash_shell.o build/obj/bash/bash_commands.o

UNINST_SRC := src/uninstall/uninstall_main.cpp
UNINST_OBJ := build/obj/uninstall/uninstall_main.o
UNINST_RC  := res/uninstall.rc
UNINST_RCO := build/res/uninstall.o

RC_SRC   := res/resource.rc
RC_OBJ   := build/res/resource.o

GUI_EXE    := bin/rift_hash.exe
CLI_EXE    := bin/rift_hash_cli.exe
CMD_EXE    := bin/rift_hash_cmd.exe
BASH_EXE   := bin/rift_hash_bash.exe
UNINST_EXE := uninstall.exe
UNINST_MSG := uninstall.msg
UNINST_DAT := uninstall.dat
DB_OUT     := out/rift_hash.db

STATIC_LIBS := $(CORE_LIB) $(DB_LIB) $(FAST_LIB) $(HEX_LIB) $(STR_LIB) $(TIME_LIB) $(CFG_LIB) $(XML_LIB) $(YAML_LIB) $(TOML_LIB)
DLL_LIBS    := $(CRYPTO_DLL) $(CRYPTO_BIN_DLL) $(AUDIT_DLL) $(AUDIT_BIN_DLL) $(B64_DLL) $(B64_BIN_DLL)

.PHONY: all icon clean rebuild snapshot rollback register unregister

all: $(GUI_EXE) $(CLI_EXE) $(CMD_EXE) $(BASH_EXE) $(UNINST_EXE) $(UNINST_MSG) $(UNINST_DAT) $(DB_OUT)

$(DB_OUT):
	@mkdir -p $(dir $(DB_OUT))
	@if [ ! -f "$(DB_OUT)" ]; then printf "# RIFT_META | PRODUCT=Rifit Hash Suite | TAG=RIFT | VER=1.2.0.0\r\n" > "$(DB_OUT)"; fi

icon: $(ICON_FILE)

$(ICON_GEN_BIN): $(ICON_GEN_SRC)
	@mkdir -p $(dir $(ICON_GEN_BIN))
	$(CXX) -std=c++17 -O2 -Wall -Wextra $< -o $@

$(ICON_FILE): $(ICON_GEN_BIN)
	@mkdir -p $(dir $(ICON_FILE))
	./$(ICON_GEN_BIN) $(ICON_FILE)

$(CORE_LIB): $(CORE_SRC)
	@mkdir -p $(dir $(CORE_OBJ)) $(dir $(CORE_LIB))
	$(CXX) $(CXXFLAGS) -c $< -o $(CORE_OBJ)
	$(AR) rcs $@ $(CORE_OBJ)

$(DB_LIB): $(DB_SRC)
	@mkdir -p $(dir $(DB_OBJ)) $(dir $(DB_LIB))
	$(CXX) $(CXXFLAGS) -c $< -o $(DB_OBJ)
	$(AR) rcs $@ $(DB_OBJ)

$(FAST_LIB): $(FAST_SRC)
	@mkdir -p $(dir $(FAST_OBJ)) $(dir $(FAST_LIB))
	$(CXX) $(CXXFLAGS) -c $< -o $(FAST_OBJ)
	$(AR) rcs $@ $(FAST_OBJ)

$(HEX_LIB): $(HEX_SRC)
	@mkdir -p $(dir $(HEX_OBJ)) $(dir $(HEX_LIB))
	$(CXX) $(CXXFLAGS) -c $< -o $(HEX_OBJ)
	$(AR) rcs $@ $(HEX_OBJ)

$(STR_LIB): $(STR_SRC)
	@mkdir -p $(dir $(STR_OBJ)) $(dir $(STR_LIB))
	$(CXX) $(CXXFLAGS) -c $< -o $(STR_OBJ)
	$(AR) rcs $@ $(STR_OBJ)

$(TIME_LIB): $(TIME_SRC)
	@mkdir -p $(dir $(TIME_OBJ)) $(dir $(TIME_LIB))
	$(CXX) $(CXXFLAGS) -c $< -o $(TIME_OBJ)
	$(AR) rcs $@ $(TIME_OBJ)

$(CFG_LIB): $(CFG_SRC)
	@mkdir -p $(dir $(CFG_OBJ)) $(dir $(CFG_LIB))
	$(CXX) $(CXXFLAGS) -c $< -o $(CFG_OBJ)
	$(AR) rcs $@ $(CFG_OBJ)

$(XML_LIB): $(XML_SRC)
	@mkdir -p $(dir $(XML_OBJ)) $(dir $(XML_LIB))
	$(CXX) $(CXXFLAGS) -c $< -o $(XML_OBJ)
	$(AR) rcs $@ $(XML_OBJ)

$(YAML_LIB): $(YAML_SRC)
	@mkdir -p $(dir $(YAML_OBJ)) $(dir $(YAML_LIB))
	$(CXX) $(CXXFLAGS) -c $< -o $(YAML_OBJ)
	$(AR) rcs $@ $(YAML_OBJ)

$(TOML_LIB): $(TOML_SRC)
	@mkdir -p $(dir $(TOML_OBJ)) $(dir $(TOML_LIB))
	$(CXX) $(CXXFLAGS) -c $< -o $(TOML_OBJ)
	$(AR) rcs $@ $(TOML_OBJ)

$(CRYPTO_RCO): $(DLL_RC) include/rift_meta.hpp
	@mkdir -p $(dir $(CRYPTO_RCO))
	$(WINDRES) -Ires -DRIFT_DLL_INTERNAL_NAME=librift_hash_crypto.dll -DRIFT_DLL_FILE_DESC=Rifit_Crypto_and_Digest_DLL $(DLL_RC) -O coff -o $@

$(CRYPTO_DLL): $(CRYPTO_SRC) $(CRYPTO_RCO)
	@mkdir -p $(dir $(CRYPTO_OBJ)) $(dir $(CRYPTO_DLL))
	$(CXX) $(CXXFLAGS) -DRIFT_CRYPTO_BUILD_DLL -c $< -o $(CRYPTO_OBJ)
	$(CXX) -shared $(CRYPTO_OBJ) $(CRYPTO_RCO) -o $@ -Wl,--out-implib,$(CRYPTO_IMPL) -Wl,--output-def,$(CRYPTO_DEF) -static-libgcc -static-libstdc++
	@if command -v $(DLLTOOL) >/dev/null 2>&1; then $(DLLTOOL) -d $(CRYPTO_DEF) -l $(CRYPTO_COFF); fi

$(CRYPTO_BIN_DLL): $(CRYPTO_DLL)
	@mkdir -p $(dir $(CRYPTO_BIN_DLL))
	cp -f $(CRYPTO_DLL) $@

$(AUDIT_RCO): $(DLL_RC) include/rift_meta.hpp
	@mkdir -p $(dir $(AUDIT_RCO))
	$(WINDRES) -Ires -DRIFT_DLL_INTERNAL_NAME=librift_audit.dll -DRIFT_DLL_FILE_DESC=Rifit_Audit_Logger_DLL $(DLL_RC) -O coff -o $@

$(AUDIT_DLL): $(AUDIT_SRC) $(AUDIT_RCO)
	@mkdir -p $(dir $(AUDIT_OBJ)) $(dir $(AUDIT_DLL))
	$(CXX) $(CXXFLAGS) -DRIFT_AUDIT_BUILD_DLL -c $< -o $(AUDIT_OBJ)
	$(CXX) -shared $(AUDIT_OBJ) $(AUDIT_RCO) -o $@ -Wl,--out-implib,$(AUDIT_IMPL) -Wl,--output-def,$(AUDIT_DEF) -static-libgcc -static-libstdc++
	@if command -v $(DLLTOOL) >/dev/null 2>&1; then $(DLLTOOL) -d $(AUDIT_DEF) -l $(AUDIT_COFF); fi

$(AUDIT_BIN_DLL): $(AUDIT_DLL)
	@mkdir -p $(dir $(AUDIT_BIN_DLL))
	cp -f $(AUDIT_DLL) $@

$(B64_RCO): $(DLL_RC) include/rift_meta.hpp
	@mkdir -p $(dir $(B64_RCO))
	$(WINDRES) -Ires -DRIFT_DLL_INTERNAL_NAME=librift_b64.dll -DRIFT_DLL_FILE_DESC=Rifit_Base64_Codec_DLL $(DLL_RC) -O coff -o $@

$(B64_DLL): $(B64_SRC) $(B64_RCO)
	@mkdir -p $(dir $(B64_OBJ)) $(dir $(B64_DLL))
	$(CXX) $(CXXFLAGS) -DRIFT_B64_BUILD_DLL -c $< -o $(B64_OBJ)
	$(CXX) -shared $(B64_OBJ) $(B64_RCO) -o $@ -Wl,--out-implib,$(B64_IMPL) -Wl,--output-def,$(B64_DEF) -static-libgcc -static-libstdc++
	@if command -v $(DLLTOOL) >/dev/null 2>&1; then $(DLLTOOL) -d $(B64_DEF) -l $(B64_COFF); fi

$(B64_BIN_DLL): $(B64_DLL)
	@mkdir -p $(dir $(B64_BIN_DLL))
	cp -f $(B64_DLL) $@

$(IO_OBJ): $(IO_SRC)
	@mkdir -p $(dir $(IO_OBJ))
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(OUT_OBJ): $(OUT_SRC)
	@mkdir -p $(dir $(OUT_OBJ))
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(UI_OBJ): $(UI_SRC)
	@mkdir -p $(dir $(UI_OBJ))
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(APP_OBJ): $(APP_SRC)
	@mkdir -p $(dir $(APP_OBJ))
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(CLI_OBJ): $(CLI_SRC)
	@mkdir -p $(dir $(CLI_OBJ))
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(CMD_OBJ): $(CMD_SRC)
	@mkdir -p $(dir $(CMD_OBJ))
	$(CXX) $(CXXFLAGS) -c $< -o $@

build/obj/bash/bash_main.o: src/bash/bash_main.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@

build/obj/bash/bash_shell.o: src/bash/bash_shell.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@

build/obj/bash/bash_commands.o: src/bash/bash_commands.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(UNINST_OBJ): $(UNINST_SRC)
	@mkdir -p $(dir $(UNINST_OBJ))
	$(CXX) -std=c++17 -O2 -Wall -Wextra -c $< -o $@

$(UNINST_RCO): $(UNINST_RC) $(ICON_FILE) include/rift_meta.hpp
	@mkdir -p $(dir $(UNINST_RCO))
	$(WINDRES) -Ires $< -O coff -o $@

$(RC_OBJ): $(RC_SRC) $(ICON_FILE) include/rift_meta.hpp
	@mkdir -p $(dir $(RC_OBJ))
	$(WINDRES) -Ires $< -O coff -o $@

$(GUI_EXE): $(STATIC_LIBS) $(DLL_LIBS) $(IO_OBJ) $(OUT_OBJ) $(UI_OBJ) $(APP_OBJ) $(RC_OBJ)
	@mkdir -p $(dir $(GUI_EXE))
	$(CXX) $(CXXFLAGS) $(IO_OBJ) $(OUT_OBJ) $(UI_OBJ) $(APP_OBJ) $(RC_OBJ) -o $@ $(GUI_LD)

$(CLI_EXE): $(STATIC_LIBS) $(DLL_LIBS) $(IO_OBJ) $(OUT_OBJ) $(CLI_OBJ) $(RC_OBJ)
	@mkdir -p $(dir $(CLI_EXE))
	$(CXX) $(CXXFLAGS) $(IO_OBJ) $(OUT_OBJ) $(CLI_OBJ) $(RC_OBJ) -o $@ $(CLI_LD)

$(CMD_EXE): $(STATIC_LIBS) $(DLL_LIBS) $(IO_OBJ) $(OUT_OBJ) $(CMD_OBJ) $(RC_OBJ)
	@mkdir -p $(dir $(CMD_EXE))
	$(CXX) $(CXXFLAGS) $(IO_OBJ) $(OUT_OBJ) $(CMD_OBJ) $(RC_OBJ) -o $@ $(CLI_LD)

$(BASH_EXE): $(STATIC_LIBS) $(DLL_LIBS) $(IO_OBJ) $(OUT_OBJ) $(BASH_OBJS) $(RC_OBJ)
	@mkdir -p $(dir $(BASH_EXE))
	$(CXX) $(CXXFLAGS) $(IO_OBJ) $(OUT_OBJ) $(BASH_OBJS) $(RC_OBJ) -o $@ $(BASH_LD)

$(UNINST_EXE): $(UNINST_OBJ) $(UNINST_RCO)
	$(CXX) -std=c++17 -O2 -Wall -Wextra $(UNINST_OBJ) $(UNINST_RCO) -o $@ $(UNINST_LD)

$(UNINST_MSG):
	@printf "RIFT_META | Rifit (RIFT) full removal notice:\r\nAll binaries, libraries, reports, logs, database (.db), and snapshots will be deleted.\r\n" > "$(UNINST_MSG)"

$(UNINST_DAT):
	@printf "RIFT_META=1\r\nPRODUCT=Rifit\r\nTAG=RIFT\r\nROOT=D:\\Rifit_018_Hash\r\nDB=out\\rift_hash.db\r\n" > "$(UNINST_DAT)"

	@REG_PATH="HKCU\\Software\\Microsoft\\Windows\\CurrentVersion\\Uninstall\\Rifit_018_Hash"; \
	reg add "$$REG_PATH" /v "DisplayName" /t REG_SZ /d "Rifit Hash Suite [RIFT]" /f >/dev/null; \
	reg add "$$REG_PATH" /v "Publisher" /t REG_SZ /d "Rifit" /f >/dev/null; \
	reg add "$$REG_PATH" /v "DisplayVersion" /t REG_SZ /d "1.2.0.0" /f >/dev/null; \
	reg add "$$REG_PATH" /v "InstallLocation" /t REG_SZ /d "D:\\Rifit_018_Hash" /f >/dev/null; \
	reg add "$$REG_PATH" /v "DisplayIcon" /t REG_SZ /d "D:\\Rifit_018_Hash\\bin\\rift_hash.exe,0" /f >/dev/null; \
	reg add "$$REG_PATH" /v "UninstallString" /t REG_SZ /d "\"D:\\Rifit_018_Hash\\uninstall.exe\"" /f >/dev/null; \
	reg add "$$REG_PATH" /v "NoModify" /t REG_DWORD /d 1 /f >/dev/null; \
	reg add "$$REG_PATH" /v "NoRepair" /t REG_DWORD /d 1 /f >/dev/null; \
	echo "Registered Rifit Hash Suite [RIFT] in Windows Installed Apps."

unregister:
	@reg delete "HKCU\\Software\\Microsoft\\Windows\\CurrentVersion\\Uninstall\\Rifit_018_Hash" /f >/dev/null 2>&1 || true
	@echo "Removed Rifit Hash Suite [RIFT] from Windows Installed Apps."

snapshot:
	@mkdir -p versions
	@STAMP=$$(date +%Y%m%d_%H%M%S); \
	OLD_FILE="versions/rift_hash_$$STAMP.old"; \
	{ \
	  echo "=== RIFT SNAPSHOT $$STAMP ==="; \
	  for f in Makefile config/rift_hash.ini include/rift_meta.hpp res/resource.rc res/uninstall.rc res/dll.rc src/main.cpp src/ui/main_window.cpp src/cli/cli_main.cpp src/cmd/cmd_main.cpp src/bash/bash_main.cpp src/bash/bash_shell.cpp src/bash/bash_commands.cpp src/uninstall/uninstall_main.cpp lib_src/rift_core/src/rift_core.cpp lib_src/rift_db/src/rift_db.cpp; do \
	    if [ -f "$$f" ]; then \
	      echo "--- FILE: $$f ---"; \
	      cat "$$f"; \
	      echo ""; \
	    fi; \
	  done; \
	} > "$$OLD_FILE"; \
	echo "Saved rollback file: $$OLD_FILE"

rollback:
	@LATEST=$$(ls -1t versions/*.old 2>/dev/null | head -n 1); \
	if [ -z "$$LATEST" ]; then echo "No .old files in versions/"; exit 1; fi; \
	echo "Restoring from $$LATEST ..."; \
	awk 'BEGIN {cur=""} /^--- FILE: / {sub(/^--- FILE: /, ""); sub(/ ---$$/, ""); cur=$$0; next} cur != "" {print >> cur}' "$$LATEST"; \
	echo "Rollback complete from $$LATEST"

clean:
	rm -rf build/obj/* build/res/* build/gen_icon.exe lib/* bin/* uninstall.exe uninstall.msg uninstall.dat res/icons/rifit.ico

rebuild: clean all


register:
	@MSYS2_ARG_CONV_EXCL='*' reg.exe add "HKCU\Software\Microsoft\Windows\CurrentVersion\Uninstall\Rifit_018_Hash" /v "DisplayName" /t REG_SZ /d "Rifit Hash Suite [RIFT]" /f >/dev/null
	@MSYS2_ARG_CONV_EXCL='*' reg.exe add "HKCU\Software\Microsoft\Windows\CurrentVersion\Uninstall\Rifit_018_Hash" /v "Publisher" /t REG_SZ /d "Rifit" /f >/dev/null
	@MSYS2_ARG_CONV_EXCL='*' reg.exe add "HKCU\Software\Microsoft\Windows\CurrentVersion\Uninstall\Rifit_018_Hash" /v "DisplayVersion" /t REG_SZ /d "1.2.0.0" /f >/dev/null
	@MSYS2_ARG_CONV_EXCL='*' reg.exe add "HKCU\Software\Microsoft\Windows\CurrentVersion\Uninstall\Rifit_018_Hash" /v "InstallLocation" /t REG_SZ /d "D:\Rifit_018_Hash" /f >/dev/null
	@MSYS2_ARG_CONV_EXCL='*' reg.exe add "HKCU\Software\Microsoft\Windows\CurrentVersion\Uninstall\Rifit_018_Hash" /v "DisplayIcon" /t REG_SZ /d "D:\Rifit_018_Hash\\bin\\rift_hash.exe,0" /f >/dev/null
	@MSYS2_ARG_CONV_EXCL='*' reg.exe add "HKCU\Software\Microsoft\Windows\CurrentVersion\Uninstall\Rifit_018_Hash" /v "UninstallString" /t REG_SZ /d "D:\Rifit_018_Hash\\uninstall.exe" /f >/dev/null
	@MSYS2_ARG_CONV_EXCL='*' reg.exe add "HKCU\Software\Microsoft\Windows\CurrentVersion\Uninstall\Rifit_018_Hash" /v "NoModify" /t REG_DWORD /d 1 /f >/dev/null
	@MSYS2_ARG_CONV_EXCL='*' reg.exe add "HKCU\Software\Microsoft\Windows\CurrentVersion\Uninstall\Rifit_018_Hash" /v "NoRepair" /t REG_DWORD /d 1 /f >/dev/null
	@echo "Registered Rifit Hash Suite [RIFT] in Windows Installed Apps."
