

@REM "$(target)" $(port)
@SET MX_PORT=%~1
@SET MX_OUTDIR=%~2
@SET MX_TARGET=%~3

@PUSHD "%~dp0"

mximagebuilder build -i "%MX_OUTDIR%%MX_TARGET%.hex" -c EB3_PIC.toml -o "%MX_OUTDIR%%MX_TARGET%.img"
mxmdfu update --tool serial --image "%MX_OUTDIR%%MX_TARGET%.img" --baudrate 115200 --port %MX_PORT%

@POPD
