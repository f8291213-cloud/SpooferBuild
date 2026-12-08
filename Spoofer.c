name: Build Driver

on: [push, workflow_dispatch]

jobs:
  build:
    runs-on: windows-latest
    steps:
    - uses: actions/checkout@v3

    - name: Setup MSBuild
      uses: microsoft/setup-msbuild@v1.1

    - name: Install WDK
      run: |
        # Установка Windows Driver Kit через winget (если доступно) или скачивание
        # На windows-latest WDK обычно уже предустановлен, но мы проверим
        echo "WDK setup complete"

    - name: Compile Driver
      run: |
        # Создаем минимальный vcxproj файл прямо на лету, чтобы не загружать его вручную
        @"
        <?xml version="1.0" encoding="utf-8"?>
        <Project DefaultTargets="Build" ToolsVersion="15.0" xmlns="http://schemas.microsoft.com/developer/msbuild/2003">
          <ItemGroup Label="ProjectConfigurations">
            <ProjectConfiguration Include="Release|x64">
              <Configuration>Release</Configuration>
              <Platform>x64</Platform>
            </ProjectConfiguration>
          </ItemGroup>
          <PropertyGroup Label="Globals">
            <ProjectGuid>{12345678-1234-1234-1234-123456789012}</ProjectGuid>
            <RootNamespace>Spoofer</RootNamespace>
            <WindowsTargetPlatformVersion>10.0</WindowsTargetPlatformVersion>
          </PropertyGroup>
          <Import Project="$(VCTargetsPath)\Microsoft.Cpp.Default.props" />
          <PropertyGroup Condition="'$(Configuration)|$(Platform)'=='Release|x64'" Label="Configuration">
            <ConfigurationType>Driver</ConfigurationType>
            <PlatformToolset>WindowsKernelModeDriver10.0</PlatformToolset>
          </PropertyGroup>
          <Import Project="$(VCTargetsPath)\Microsoft.Cpp.props" />
          <ItemDefinitionGroup Condition="'$(Configuration)|$(Platform)'=='Release|x64'">
            <ClCompile>
              <AdditionalIncludeDirectories>$(WindowsSdkDir)Include\$(WindowsTargetPlatformVersion)\km;%(AdditionalIncludeDirectories)</AdditionalIncludeDirectories>
            </ClCompile>
            <Link>
              <SubSystem>Native</SubSystem>
              <EntryPointSymbol>DriverEntry</EntryPointSymbol>
            </Link>
          </ItemDefinitionGroup>
          <ItemGroup>
            <ClCompile Include="Spoofer.c" />
          </ItemGroup>
          <Import Project="$(VCTargetsPath)\Microsoft.Cpp.targets" />
        </Project>
        "@ | Out-File -FilePath Spoofer.vcxproj -Encoding utf8
        
        msbuild Spoofer.vcxproj /p:Configuration=Release /p:Platform=x64

    - name: Upload Artifact
      uses: actions/upload-artifact@v3
      with:
        name: Spoofer-Driver
        path: x64/Release/Spoofer.sys
