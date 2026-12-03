@echo off
setlocal EnableDelayedExpansion
echo ====================================================================
echo  AUTO-ACTUALIZADOR E INSTALADOR DE EXTENSION UPL+ PARA IDEs
echo ====================================================================
echo.

set "EXT_SRC=%~dp0upl-vscode"

:: Extraer version automaticamente desde package.json (sin hardcodear)
set "EXT_VER=2.2.3"
for /f "tokens=2 delims=:," %%A in ('findstr /C:"\"version\"" "%EXT_SRC%\package.json"') do (
    set "RAW_VER=%%~A"
    set "RAW_VER=!RAW_VER: =!"
    set "RAW_VER=!RAW_VER:"=!"
    if not "!RAW_VER!"=="" set "EXT_VER=!RAW_VER!"
)

echo [INFO] Version detectada en package.json: v!EXT_VER!
set "VSCODE_EXT_DIR=%USERPROFILE%\.vscode\extensions\noxferion.upl-lang-!EXT_VER!"
set "ANTIGRAVITY_IDE_EXT_DIR=%USERPROFILE%\.antigravity-ide\extensions\noxferion.upl-lang-!EXT_VER!"
set "ANTIGRAVITY_EXT_DIR=%USERPROFILE%\.antigravity\extensions\noxferion.upl-lang-!EXT_VER!"
set "VSIX_OUT=%EXT_SRC%\upl-lang-!EXT_VER!.vsix"

echo [0/3] Empaquetando archivo VSIX estandarizado (upl-lang-!EXT_VER!.vsix)...
python -c "import os, zipfile; ver=r'!EXT_VER!'; src=r'%EXT_SRC%'.rstrip('\\/'); vsix=r'!VSIX_OUT!'; ct='<?xml version=\"1.0\" encoding=\"utf-8\"?>\n<Types xmlns=\"http://schemas.openxmlformats.org/package/2006/content-types\"><Default Extension=\".json\" ContentType=\"application/json\"/><Default Extension=\".md\" ContentType=\"text/markdown\"/><Default Extension=\".png\" ContentType=\"image/png\"/><Default Extension=\".vsixmanifest\" ContentType=\"text/xml\"/></Types>'; mf='<?xml version=\"1.0\" encoding=\"utf-8\"?>\n<PackageManifest Version=\"2.0.0\" xmlns=\"http://schemas.microsoft.com/developer/vsx-schema/2011\" xmlns:d=\"http://schemas.microsoft.com/developer/vsx-schema-design/2011\">\n  <Metadata>\n    <Identity Language=\"en-US\" Id=\"upl-lang\" Version=\"'+ver+'\" Publisher=\"noxferion\" />\n    <DisplayName>Universal Polyglot Layer (UPL)</DisplayName>\n    <Description xml:space=\"preserve\">Soporte oficial de lenguaje para Universal Polyglot Layer (UPL): sintaxis bilingue, modulos de sistemas, decoradores y compilador nativo UPLC.</Description>\n    <Tags>upl,systems programming,native,c99,nasm,polyglot,snippet,UPL,UniversalPolyglotLayer</Tags>\n    <Categories>Programming Languages</Categories>\n    <GalleryFlags>Public</GalleryFlags>\n    <Properties>\n      <Property Id=\"Microsoft.VisualStudio.Code.Engine\" Value=\"^1.75.0\" />\n      <Property Id=\"Microsoft.VisualStudio.Code.ExtensionDependencies\" Value=\"\" />\n      <Property Id=\"Microsoft.VisualStudio.Code.ExtensionPack\" Value=\"\" />\n      <Property Id=\"Microsoft.VisualStudio.Code.ExtensionKind\" Value=\"ui,workspace,web\" />\n      <Property Id=\"Microsoft.VisualStudio.Code.LocalizedLanguages\" Value=\"\" />\n      <Property Id=\"Microsoft.VisualStudio.Services.GitHubFlavoredMarkdown\" Value=\"true\" />\n      <Property Id=\"Microsoft.VisualStudio.Services.Content.Pricing\" Value=\"Free\" />\n    </Properties>\n    <Icon>extension/images/icon.png</Icon>\n  </Metadata>\n  <Installation>\n    <InstallationTarget Id=\"Microsoft.VisualStudio.Code\" />\n  </Installation>\n  <Dependencies />\n  <Assets>\n    <Asset Type=\"Microsoft.VisualStudio.Code.Manifest\" Path=\"extension/package.json\" Addressable=\"true\" />\n    <Asset Type=\"Microsoft.VisualStudio.Services.Content.Details\" Path=\"extension/readme.md\" Addressable=\"true\" />\n    <Asset Type=\"Microsoft.VisualStudio.Services.Icons.Default\" Path=\"extension/images/icon.png\" Addressable=\"true\" />\n  </Assets>\n</PackageManifest>'; z=zipfile.ZipFile(vsix,'w',zipfile.ZIP_DEFLATED); z.writestr('extension.vsixmanifest',mf.encode('utf-8')); z.writestr('[Content_Types].xml',ct.encode('utf-8')); [z.write(os.path.join(r,f), 'extension/'+('readme.md' if os.path.relpath(os.path.join(r,f),src).replace('\\','/').lower()=='readme.md' else os.path.relpath(os.path.join(r,f),src).replace('\\','/'))) for r,_,fs in os.walk(src) for f in fs if not f.lower().endswith('.vsix')]; z.close()"
if exist "!VSIX_OUT!" (
    echo   [OK] Paquete VSIX generado con rutas POSIX: upl-lang-!EXT_VER!.vsix
)

echo.
echo [1/3] Actualizando extension v!EXT_VER! en VS Code / Cursor / VSCodium...
if not "%~1"=="--auto" (
    where code >nul 2>nul
    if !ERRORLEVEL! equ 0 (
        call code --install-extension "!VSIX_OUT!" --force >nul 2>nul
        echo   [OK] Extension UPL v!EXT_VER! instalada via CLI code en VS Code.
    )
) else if exist "%USERPROFILE%\.vscode\extensions" (
    for /d %%D in ("%USERPROFILE%\.vscode\extensions\noxferion.upl-lang-*") do rmdir /s /q "%%D" 2>nul
    xcopy /E /I /Y "%EXT_SRC%" "!VSCODE_EXT_DIR!" >nul 2>nul
    del /q "!VSCODE_EXT_DIR!\*.vsix" 2>nul
    echo   [OK] Extension UPL v!EXT_VER! sincronizada en VS Code.
)

echo.
echo [2/3] Actualizando extension v!EXT_VER! en Antigravity IDE...
if not "%~1"=="--auto" (
    where antigravity-ide >nul 2>nul
    if !ERRORLEVEL! equ 0 (
        call antigravity-ide --install-extension "!VSIX_OUT!" --force >nul 2>nul
        echo   [OK] Extension UPL v!EXT_VER! instalada via CLI antigravity-ide en Antigravity IDE.
    ) else (
        where antigravity >nul 2>nul
        if !ERRORLEVEL! equ 0 (
            call antigravity --install-extension "!VSIX_OUT!" --force >nul 2>nul
            echo   [OK] Extension UPL v!EXT_VER! instalada via CLI antigravity en Antigravity IDE.
        )
    )
) else (
    if exist "%USERPROFILE%\.antigravity-ide\extensions" (
        for /d %%D in ("%USERPROFILE%\.antigravity-ide\extensions\noxferion.upl-lang-*") do rmdir /s /q "%%D" 2>nul
        xcopy /E /I /Y "%EXT_SRC%" "!ANTIGRAVITY_IDE_EXT_DIR!" >nul 2>nul
        del /q "!ANTIGRAVITY_IDE_EXT_DIR!\*.vsix" 2>nul
        echo   [OK] Extension UPL v!EXT_VER! sincronizada en Antigravity IDE.
    )
    if exist "%USERPROFILE%\.antigravity\extensions" (
        for /d %%D in ("%USERPROFILE%\.antigravity\extensions\noxferion.upl-lang-*") do rmdir /s /q "%%D" 2>nul
        xcopy /E /I /Y "%EXT_SRC%" "!ANTIGRAVITY_EXT_DIR!" >nul 2>nul
        del /q "!ANTIGRAVITY_EXT_DIR!\*.vsix" 2>nul
    )
)

echo.
echo [3/3] Soporte para Notepad++:
echo   El archivo de definicion de lenguaje se encuentra en:
echo   %~dp0notepadpp\upl_notepadpp.xml
echo.
echo ====================================================================
echo  ACTUALIZACION v!EXT_VER! COMPLETADA CON EXITO.
echo ====================================================================
if "%~1"=="--auto" exit /b 0
pause
