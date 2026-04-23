using System.IO;
using System.Windows.Input;
using Desktop.Core.Cameras;
using Desktop.Core.Interfaces;
using Desktop.Core.Primitives;
using Desktop.Core.Shaders;
using Desktop.Core.Shapes;
using OpenTK.Graphics.OpenGL;
using OpenTK.Mathematics;
using OpenTK.Windowing.GraphicsLibraryFramework;
using OpenTK.Wpf;

namespace Desktop.Core.Services;

public class GPUOpenGLRenderingService : IRenderService
{

    private float _x = 0.0f;
    private float _y = 0.0f;
    private float _z = -3.0f;

    private List<IShape>? _shapes;

    private const string _vertexStaticSource = "D:\\CodeRepos\\Maga_dir\\dissert\\MastersThesis\\Desktop\\Core\\Shaders\\static\\staticShader.vert";
    private const string _fragmentStaticSource = "D:\\CodeRepos\\Maga_dir\\dissert\\MastersThesis\\Desktop\\Core\\Shaders\\static\\staticShader.frag";
    private const string _vertexDynamicSource = "D:\\CodeRepos\\Maga_dir\\dissert\\MastersThesis\\Desktop\\Core\\Shaders\\dynamic\\dynamicShader.vert";
    private const string _fragmentDynamicSource = "D:\\CodeRepos\\Maga_dir\\dissert\\MastersThesis\\Desktop\\Core\\Shaders\\dynamic\\dynamicShader.frag";

    private readonly (float r, float g, float b, float a) _backGround = (0.2f, 0.3f, 0.3f, 1.0f);

    private StaticShader? _staticShader;
    private DynamicShader? _dynamicShader;
    private GroundRockShader? _rockShader;

    private Matrix4 _view;
    private Matrix4 _projection;

    private bool _isMouseDown = false;

    private Vector3 _cameraInitialPosition;

    private ExampleCamera _camera;

    private void InitShapes(List<IShape> shapes)
    {
        _staticShader = new StaticShader(_vertexStaticSource, _fragmentStaticSource);
        _dynamicShader = new DynamicShader(_vertexDynamicSource, _fragmentDynamicSource);
        _rockShader = new GroundRockShader([0.9f, 0.4f, 0.5f]);

        //shapes.Add(GroundRock.Create(_rockShader, [-1.0f, -1.0f, -1.0f, 
        //                                            1.0f,  1.0f,  1.0f]));

        
        // Quad
        //shapes.Add(MockQuad.Create(_dynamicShader, 
        //                           [0.25f, -0.75f, 0.0f, 
        //                            0.75f, -0.75f, 0.0f,
        //                            0.75f, -0.25f, 0.0f,
        //                            0.25f, -0.25f, 0.0f]));
        
        shapes.Add(MockQuad.Create(_rockShader, 
                                   [0.25f, -0.75f, 0.0f, 
                                    0.75f, -0.75f, 0.0f,
                                    0.75f, -0.25f, 0.0f,
                                    0.25f, -0.25f, 0.0f]));

        //shapes.Add(MockTriangle.Create(_staticShader,
        //                            [-0.5f,  0.25f, 0.0f,
        //                            -0.25f, 0.75f, 0.0f,
        //                            -0.75f, 0.75f, 0.0f]));
        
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

        var cameraInitialPosition = new Vector3(0.0f, 0.0f, 0.0f);

        //_camera = new ExampleCamera(cameraInitialPosition, )

        //_view = Matrix4.CreateTranslation(_x, _y, _z);
        //_projection = Matrix4.CreatePerspectiveFieldOfView(MathHelper.DegreesToRadians(45f), 800 / (float) 450, 0.1f, 100.0f);
    }

    public void OnRender(TimeSpan delta)
    {
        GL.Clear(ClearBufferMask.ColorBufferBit | ClearBufferMask.DepthBufferBit);    
        foreach(var shape in _shapes ?? [])
        {
            shape.Render();
        }

        _view = Matrix4.CreateTranslation(_x, _y, _z);
        _projection = Matrix4.CreatePerspectiveFieldOfView(MathHelper.DegreesToRadians(45f), 800 / (float) 450, 0.1f, 100.0f);
        var model = Matrix4.Identity * Matrix4.CreateRotationX((float)MathHelper.DegreesToRadians(50.0f));

        _rockShader!.SetMatrix4("model", model);
        _rockShader.SetMatrix4("view", _view);
        _rockShader.SetMatrix4("projection", _projection);
        
        if (_isMouseDown)
        {
            if (Keyboard.IsKeyDown(Key.W)) _y += 0.025f;
            if (Keyboard.IsKeyDown(Key.S)) _y -= 0.025f;            
            if (Keyboard.IsKeyDown(Key.A)) _x -= 0.025f;
            if (Keyboard.IsKeyDown(Key.D)) _x += 0.025f;            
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

    public void OnKeyDown(object sender, KeyEventArgs args)
    {
        throw new NotImplementedException();
    }

    public void OnKeyUp(object sender, KeyEventArgs args)
    {
        throw new NotImplementedException();
    }

    public void OnMouseEnter(object sender, MouseEventArgs args) => _isMouseDown = true;
    public void OnMouseLeave(object sender, MouseEventArgs args) => _isMouseDown = false;
}