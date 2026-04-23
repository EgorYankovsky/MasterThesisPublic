using System.Windows.Input;
using Desktop.Core.Interfaces;
using Desktop.Core.Primitives;
using OpenTK.Graphics.OpenGL;
using OpenTK.Wpf;

namespace Desktop.Core.Services;

public class OpenGLRenderingService : IRenderService
{
    public void OnKeyDown(object sender, KeyEventArgs args)
    {
        throw new NotImplementedException();
    }

    public void OnKeyUp(object sender, KeyEventArgs args)
    {
        throw new NotImplementedException();
    }

    public void OnMouseEnter(object sender, MouseEventArgs args)
    {
        throw new NotImplementedException();
    }

    public void OnMouseLeave(object sender, MouseEventArgs args)
    {
        throw new NotImplementedException();
    }

    public void OnReady()
    {
        GL.ClearColor(0.9f, 0.1f, 0.3f, 1.0f);
        int bufferObject = GL.GenBuffer();
        GL.BindBuffer(BufferTarget.ArrayBuffer, bufferObject);
    }

    public void OnRender(TimeSpan delta)
    {
        GL.Clear(ClearBufferMask.ColorBufferBit | ClearBufferMask.DepthBufferBit);
    
        float[] vrts = [0.0f, 0.0f, 0.0f, 
                        0.5f, 0.0f, 0.0f,
                        0.0f, 0.5f, 0.0f];

        var trngl = Triangle.Create(vrts);

        GL.Begin(trngl.GetPrimitiveType());
        
        var shp = trngl.GetVertices();
 
        //GL.BufferData(BufferTarget.ArrayBuffer, shp.Length * sizeof(float), shp, BufferUsageHint.StaticDraw);
        //var _arrayObject = GL.GenVertexArray();
        //GL.BindVertexArray(_arrayObject);
        //GL.VertexAttribPointer(0, 3, VertexAttribPointerType.Float, false, 3 * sizeof(float), 0);


        for (int i = 0; i < shp.Length; i += 3)
        {
            GL.Vertex3(shp[i], shp[i + 1], shp[i + 2]);
        }
        GL.End();
    }

    public void OnUnload()
    {
        throw new NotImplementedException();
    }
}