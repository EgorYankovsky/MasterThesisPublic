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

    private int _elementBufferObject;

    private int _vertexBufferObject;

    private int _vertexArrayObject;

    private float[]? _vertices;

    private uint[]? _indices;


    //private float[] _verticesColor =
    //[
    //    // positions        // colors
    //    0.5f, -0.5f, 0.0f,  1.0f, 0.0f, 0.0f,   // bottom right
    //   -0.5f, -0.5f, 0.0f,  0.0f, 1.0f, 0.0f,   // bottom left
    //    0.0f,  0.5f, 0.0f,  0.0f, 0.0f, 1.0f    // top 
    //];

    private IShader? _staticShader;
    private IShader? _dynamicShader;

    private void InitShapes(List<IShape> shapes)
    {

        _staticShader = new StaticShader(_vertexStaticSource, _fragmentStaticSource);
        _dynamicShader = new DynamicShader(_vertexDynamicSource, _fragmentDynamicSource);

        // Point.
        //shapes.Add(Point.Create([0.2f, 0.3f, 0.5f]));


        // Line.
        //shapes.Add(Line.Create([-0.2f, -0.3f, -0.5f,
        //                         0.1f,  0.2f,  0.4f]));

        // Triangle.

        // Polygon.

        // Quad
        shapes.Add(MockQuad.Create(_dynamicShader, 
                                   [0.25f, -0.75f, 0.0f, 
                                    0.75f, -0.75f, 0.0f,
                                    0.75f, -0.25f, 0.0f,
                                    0.25f, -0.25f, 0.0f]));

        //shapes.Add(MockQuad.Create(_vertexSource, _fragmentSource, 
        //                           [0.25f, 0.25f, 0.0f, 
        //                            0.75f, 0.25f, 0.0f,
        //                            0.75f, 0.75f, 0.0f,
        //                            0.25f, 0.75f, 0.0f]));

        shapes.Add(MockTriangle.Create(_staticShader,
                                    [-0.5f,  0.25f, 0.0f,
                                    -0.25f, 0.75f, 0.0f,
                                    -0.75f, 0.75f, 0.0f]));


        //shapes.Add(Quad.Create([ 0.25f, -0.75f, 0.0f, 
        //                         0.75f, -0.75f, 0.0f,
        //                         0.75f, -0.25f, 0.0f,
        //                         0.25f, -0.25f, 0.0f]));

        //shapes.Add(Quad.Create([ 0.25f, 0.25f, 0.0f, 
        //                         0.75f, 0.25f, 0.0f,
        //                         0.75f, 0.75f, 0.0f,
        //                         0.25f, 0.75f, 0.0f]));
        // Quad
        //shapes.Add(Quad.Create([-0.75f,  0.25f, 0.0f, 
        //                        -0.25f,  0.25f, 0.0f,
        //                        -0.25f,  0.75f, 0.0f,
        //                        -0.75f,  0.75f, 0.0f]));

        //shapes.Add(Triangle.Create([-0.5f,  0.25f, 0.0f,
        //                            -0.25f, 0.75f, 0.0f,
        //                            -0.75f, 0.75f, 0.0f]));

    }

    public void OnReady()
    {
        _shapes = [];
        InitShapes(_shapes);

        GL.ClearColor(_backGround.r, _backGround.g, _backGround.b, _backGround.a);
        //uint index = 0;

        //List<float> verticesList = [];
        //List<uint> indexesList = [];
        foreach (var shape in _shapes)
        {
            shape.Ready();
            //var shapeVrts = shape.GetVertices();
            //var shapeIndc = shape.GetIndexes();
            //verticesList.AddRange(shapeVrts);
            //Array.ForEach(shapeIndc, item => indexesList.Add(index + item));
            //index = indexesList.Max() + 1;
            //indexesList.AddRange(shapeIndc);
        }

        //_vertices = [.. verticesList];
        //_indices = [.. indexesList];
//
        //_vertexBufferObject = GL.GenBuffer();
        //GL.BindBuffer(BufferTarget.ArrayBuffer, _vertexBufferObject);
        //GL.BufferData(BufferTarget.ArrayBuffer, _vertices.Length * sizeof(float), _vertices, 
        //              BufferUsageHint.StaticDraw);
//
        //_vertexArrayObject = GL.GenVertexArray();
        //GL.BindVertexArray(_vertexArrayObject);
        //GL.VertexAttribPointer(0, 3, VertexAttribPointerType.Float, false, 3 * sizeof(float), 0);
        //GL.EnableVertexAttribArray(0);
//
        //_elementBufferObject = GL.GenBuffer();
        //GL.BindBuffer(BufferTarget.ElementArrayBuffer, _elementBufferObject);
        //GL.BufferData(BufferTarget.ElementArrayBuffer, _indices.Length * sizeof(uint), _indices, BufferUsageHint.StaticDraw);
//
        //GL.BindBuffer(BufferTarget.ArrayBuffer, 0);
        //GL.BindVertexArray(0);

        // ! Unexpected rofl.
        //_shapes[0].UseShader();


        /*
        // Init test shapes.
        List<IPrimitive> shapes = [];
        InitShapes(shapes);

        // Fill background color.
        GL.ClearColor(_backGround.r, _backGround.g, _backGround.b, _backGround.a);
        uint index = 0;
        List<float> verticesList = [];
        List<uint> indexesList = [];
        foreach (var shape in shapes)
        {
            var shapeVrts = shape.GetVertices();
            var shapeIndc = shape.GetIndexes();
            verticesList.AddRange(shapeVrts);
            Array.ForEach(shapeIndc, item => indexesList.Add(index + item));
            index = indexesList.Max() + 1;
            //indexesList.AddRange(shapeIndc);
        }

        _vertices = [.. verticesList];
        _indices = [.. indexesList];

        //float[] vrts = [-0.5f, -0.5f, 0.0f, 
        //                 0.5f, -0.5f, 0.0f,
        //                 0.5f,  0.5f, 0.0f,
        //                -0.5f,  0.5f, 0.0f];
        //var trngl = Triangle.Create(vrts);
        //_vertices = trngl.GetVertices();


        _vertexBufferObject = GL.GenBuffer();
        GL.BindBuffer(BufferTarget.ArrayBuffer, _vertexBufferObject);
        GL.BufferData(BufferTarget.ArrayBuffer, _vertices.Length * sizeof(float), _vertices, 
                      BufferUsageHint.StaticDraw);


        _vertexArrayObject = GL.GenVertexArray();
        GL.BindVertexArray(_vertexArrayObject);
        GL.VertexAttribPointer(0, 3, VertexAttribPointerType.Float, false, 3 * sizeof(float), 0);
        GL.EnableVertexAttribArray(0);

        _elementBufferObject = GL.GenBuffer();
        GL.BindBuffer(BufferTarget.ElementArrayBuffer, _elementBufferObject);
        GL.BufferData(BufferTarget.ElementArrayBuffer, _indices.Length * sizeof(uint), _indices, BufferUsageHint.StaticDraw);


        _shader = new Shader(_vertexSource, _fragmentSource);

        _shader.Use();
        */
    }

    public void OnRender(TimeSpan delta)
    {
        GL.Clear(ClearBufferMask.ColorBufferBit | ClearBufferMask.DepthBufferBit);

        //var transform = Matrix4.Identity;
        //transform *= Matrix4.CreateRotationX(MathHelper.DegreesToRadians(45.0f));
        //transform *= Matrix4.CreateScale(1.1f);
        //transform *= Matrix4.CreateTranslation(0.1f, 0.1f, 0.1f);

        
        foreach(var shape in _shapes)
        {
            shape.Render();
            //shape.UseShader(_vertexArrayObject, _vertexBufferObject);
        }
        


        //_shapes[0].UseShader();
        ////_shader!.Use();
//
        ////_shader.SetMatrix4("transform", transform);
//
        //_time += 5e-2f;
        //float green = 0.5F * MathF.Sin(_time) + 0.5F;
        //float s = 0.5f * MathF.Sqrt(2);
        ////float v = 0.5F * MathF.Cos(_time) + 0.5F;
        //float red = MathF.Max(MathF.Sin(0.75f * _time), MathF.Max(MathF.Cos(0.75f * _time), s));
        //
        //int vertexColorLocation = GL.GetUniformLocation(_shapes[0].ShaderHandler(), "quadColor");
        //GL.Uniform4(vertexColorLocation, red, 0.0f, 0.0f, 1.0f);
//
        //GL.BindVertexArray(_vertexArrayObject);
        //GL.DrawArrays(PrimitiveType.Triangles, 0, 3);
        //GL.DrawElements(PrimitiveType.Triangles, _indices!.Length, DrawElementsType.UnsignedInt, 0);
    }

    public void OnUnload()
    {
        GL.BindBuffer(BufferTarget.ArrayBuffer, 0);
        GL.BindVertexArray(0);
        GL.UseProgram(0);
        // Delete all the resources.
        GL.DeleteBuffer(_vertexBufferObject);
        GL.DeleteVertexArray(_vertexArrayObject);
        GL.DeleteProgram(_staticShader!.Handle());
        GL.DeleteProgram(_dynamicShader!.Handle());
        _staticShader.Dispose();
        _dynamicShader.Dispose();
    }
}