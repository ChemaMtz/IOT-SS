# 🚀 Comandos Git para Subir el Proyecto

## Paso 1: Verificar Estado Actual
```bash
git status
```

## Paso 2: Inicializar Repositorio (si aún no lo has hecho)
```bash
git init
```

## Paso 3: Agregar Todos los Archivos
```bash
git add .
```

## Paso 4: Verificar Qué se Subirá
```bash
git status
```

**⚠️ IMPORTANTE: Verifica que `config.h` NO aparezca en la lista.**
Debería aparecer como "ignored" o no aparecer.

## Paso 5: Hacer el Primer Commit
```bash
git commit -m "Initial commit: Sistema de monitoreo ambiental LoRa-MQTT

- Gateway LoRa-MQTT con soporte WiFi
- Nodo sensor con DS18B20, humedad y gas
- Protocolo de comunicación LoRa personalizado
- Integración con broker MQTT
- Display OLED para monitoreo local
- Documentación completa en README.md"
```

## Paso 6: Crear Repositorio en GitHub

1. Ve a [GitHub](https://github.com)
2. Click en el botón **"New"** o **"+"** → **"New repository"**
3. Nombre sugerido: `lora-mqtt-environmental-monitoring`
4. Descripción: `Sistema IoT de monitoreo ambiental usando LoRa y MQTT`
5. Selecciona **Público** o **Privado** según prefieras
6. **NO** marques "Initialize with README" (ya lo tienes)
7. Click en **"Create repository"**

## Paso 7: Conectar con GitHub
```bash
# Reemplaza TU_USUARIO y TU_REPOSITORIO con tus datos
git remote add origin https://github.com/TU_USUARIO/TU_REPOSITORIO.git

# O si usas SSH:
git remote add origin git@github.com:TU_USUARIO/TU_REPOSITORIO.git
```

## Paso 8: Verificar la Conexión
```bash
git remote -v
```

## Paso 9: Subir el Código
```bash
# Primera vez (crea la rama main y sube)
git push -u origin main

# Si tu rama se llama "master" en lugar de "main":
git branch -M main
git push -u origin main
```

## Paso 10: Verificar en GitHub
Abre tu navegador y ve a tu repositorio en GitHub para verificar que todo se subió correctamente.

---

## 🔧 Comandos Adicionales Útiles

### Si Necesitas Actualizar el Repositorio Después
```bash
# Ver cambios
git status

# Agregar archivos modificados
git add .

# Hacer commit
git commit -m "Descripción de los cambios"

# Subir a GitHub
git push
```

### Si Olvidaste Ignorar config.h y Ya lo Subiste
```bash
# Eliminar del repositorio pero mantener local
git rm --cached LoRa_MQTT.2Resptor/config.h
git rm --cached LoRa_TTTv1/config.h

# Commit y push
git commit -m "Remover archivos de configuración sensibles"
git push
```

### Ver Historial de Commits
```bash
git log --oneline
```

### Crear Nueva Rama para Desarrollo
```bash
# Crear y cambiar a nueva rama
git checkout -b development

# Subir la nueva rama
git push -u origin development
```

### Deshacer Cambios No Guardados
```bash
# Deshacer cambios en un archivo específico
git checkout -- nombre_archivo.ino

# Deshacer todos los cambios
git reset --hard
```

---

## ✅ Checklist Final Antes de Push

- [ ] `config.h` está en `.gitignore` y NO aparece en `git status`
- [ ] `config.h.example` SÍ está incluido en el commit
- [ ] README.md está completo y actualizado
- [ ] LICENSE está incluido
- [ ] No hay credenciales WiFi/MQTT en ningún archivo .ino
- [ ] El código compila sin errores
- [ ] Has probado que funciona localmente

---

## 🎯 Estructura de Commits Recomendada

```bash
# Primer commit
git commit -m "Initial commit: Estructura base del proyecto"

# Commits siguientes (ejemplo)
git commit -m "feat: Agregar soporte para múltiples sensores"
git commit -m "fix: Corregir reconexión WiFi"
git commit -m "docs: Actualizar guía de calibración"
git commit -m "refactor: Separar funciones en módulos"
```

**Prefijos recomendados:**
- `feat:` Nueva funcionalidad
- `fix:` Corrección de bug
- `docs:` Cambios en documentación
- `refactor:` Refactorización de código
- `test:` Agregar tests
- `chore:` Mantenimiento general

---

## 📞 Si Tienes Problemas

### Error: "fatal: not a git repository"
```bash
git init
```

### Error: "remote origin already exists"
```bash
git remote remove origin
git remote add origin TU_URL
```

### Error de autenticación
Si GitHub pide usuario y contraseña pero no funciona:
1. Ve a GitHub → Settings → Developer settings → Personal access tokens
2. Genera un nuevo token (classic)
3. Usa el token como contraseña

### Mejor: Configurar SSH
```bash
# Generar clave SSH
ssh-keygen -t ed25519 -C "tu_email@example.com"

# Copiar la clave pública
cat ~/.ssh/id_ed25519.pub

# Agregar a GitHub: Settings → SSH and GPG keys → New SSH key
```

---

## 🌟 Sugerencias para el README de GitHub

Agrega badges al inicio del README:

```markdown
# 📡 Sistema de Monitoreo Ambiental con LoRa y MQTT

![License](https://img.shields.io/badge/license-MIT-blue.svg)
![Arduino](https://img.shields.io/badge/Arduino-Compatible-green.svg)
![ESP32](https://img.shields.io/badge/ESP32-LoRa-orange.svg)
![Status](https://img.shields.io/badge/status-active-success.svg)
```

---

¡Listo! Tu proyecto está preparado para Git. 🚀
