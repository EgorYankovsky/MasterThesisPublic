using OpenTK.Mathematics;

namespace Desktop.Core.Interfaces;

public interface IShader
{
    bool Compile();
    void Use();
    void Use(int vao, int vbo);
    void SetInt(string name, int data);
    void SetFloat(string name, float data);
    void SetMatrix4(string name, Matrix4 data);
    void SetVector3(string name, Vector3 data);
    void Dispose();
    int Handle();
    int GetAttribLocation(string attribName);
}