using Desktop.Core.Interfaces;
using OpenTK.Graphics.OpenGL;
using OpenTK.Wpf;

namespace Desktop.Core.Services;

public class OpenGLRenderingService : IRenderService
{
    public void OnReady()
    {
        GL.ClearColor(0.9f, 0.1f, 0.3f, 1.0f);
    }

    public void OnRender(TimeSpan delta)
    {
        GL.Clear(ClearBufferMask.ColorBufferBit | ClearBufferMask.DepthBufferBit);
    
        // --- ВАШ КОД ОТРИСОВКИ ---
        // Например, нарисовать треугольник
    
        GL.Begin(PrimitiveType.Triangles);
        GL.Vertex2(-0.5f, -0.5f);
        GL.Vertex2( 0.5f, -0.5f);
        GL.Vertex2( 0.0f,  0.5f);
        GL.End();
    }
}