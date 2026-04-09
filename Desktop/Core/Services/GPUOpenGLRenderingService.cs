using System.IO;
using Desktop.Core.Interfaces;
using Desktop.Core.Primitives;
using Desktop.Core.Shaders;
using Desktop.Core.Shapes;
using OpenTK.Graphics.OpenGL;
using OpenTK.Mathematics;
using OpenTK.Wpf;

namespace Desktop.Core.Services;

public class GPUOpenGLRenderingService : IRenderService
{

    private List<IShape>? _shapes;

    private const string _vertexStaticSource = "D:\\CodeRepos\\Maga_dir\\dissert\\MastersThesis\\Desktop\\Core\\Shaders\\static\\staticShader.vert";
    private const string _fragmentStaticSource = "D:\\CodeRepos\\Maga_dir\\dissert\\MastersThesis\\Desktop\\Core\\Shaders\\static\\staticShader.frag";
    private const string _vertexDynamicSource = "D:\\CodeRepos\\Maga_dir\\dissert\\MastersThesis\\Desktop\\Core\\Shaders\\dynamic\\dynamicShader.vert";
    private const string _fragmentDynamicSource = "D:\\CodeRepos\\Maga_dir\\dissert\\MastersThesis\\Desktop\\Core\\Shaders\\dynamic\\dynamicShader.frag";

    private readonly (float r, float g, float b, float a) _backGround = (0.2f, 0.3f, 0.3f, 1.0f);

    private StaticShader? _staticShader;
    private DynamicShader? _dynamicShader;

    private void InitShapes(List<IShape> shapes)
    {
        _staticShader = new StaticShader(_vertexStaticSource, _fragmentStaticSource);
        _dynamicShader = new DynamicShader(_vertexDynamicSource, _fragmentDynamicSource);

        // Quad
        shapes.Add(MockQuad.Create(_dynamicShader, 
                                   [0.25f, -0.75f, 0.0f, 
                                    0.75f, -0.75f, 0.0f,
                                    0.75f, -0.25f, 0.0f,
                                    0.25f, -0.25f, 0.0f]));

        shapes.Add(MockTriangle.Create(_staticShader,
                                    [-0.5f,  0.25f, 0.0f,
                                    -0.25f, 0.75f, 0.0f,
                                    -0.75f, 0.75f, 0.0f]));
    }

    public void OnReady()
    {
        _shapes = [];
        InitShapes(_shapes);
        GL.ClearColor(_backGround.r, _backGround.g, _backGround.b, _backGround.a);
        foreach (var shape in _shapes)
        {
            shape.Ready();
        }
    }

    public void OnRender(TimeSpan delta)
    {
        GL.Clear(ClearBufferMask.ColorBufferBit | ClearBufferMask.DepthBufferBit);    
        foreach(var shape in _shapes ?? [])
        {
            shape.Render();
        }
    }

    public void OnUnload()
    {
        GL.BindBuffer(BufferTarget.ArrayBuffer, 0);
        GL.BindVertexArray(0);
        GL.UseProgram(0);
        // Delete all the resources.
        foreach (var shape in _shapes!)
        {
            shape.Unload();
        }
        GL.DeleteProgram(_staticShader!.Handle());
        GL.DeleteProgram(_dynamicShader!.Handle());
        _staticShader.Dispose();
        _dynamicShader.Dispose();
    }
}