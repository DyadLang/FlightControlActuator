// The replay picture: an electric ram moves a control surface through a lever arm.
//
// One scene unit is 100 mm. The lever arm (0.1 m) and all motion come from the model. The model has
// no wing or housing, so those shapes are simple and not to scale. Signals: ram (mm), angle (deg),
// lag (mm, the distance of the ram behind its command) and supply (V).
export function createScene(T, canvas) {
  const ARM = 1, MM = 0.01, DEG = Math.PI / 180, RAM_LENGTH = 2.1, FAIL = new T.Color('#ff7a66'), CALM = new T.Color('#5b6bd6');
  const renderer = new T.WebGLRenderer({canvas, antialias: true, alpha: true, preserveDrawingBuffer: true});
  renderer.toneMapping = T.ACESFilmicToneMapping;
  const scene = new T.Scene(), camera = new T.PerspectiveCamera(24, 2, 0.1, 100);
  const pm = new T.PMREMGenerator(renderer);
  scene.environment = pm.fromScene(new T.RoomEnvironment(), 0.04).texture;
  scene.environmentIntensity = 0.55;
  const sun = new T.DirectionalLight('#ffffff', 2.2);
  sun.position.set(-3, 6, 7);
  scene.add(sun);

  const paint = (color, metalness = 0.1, roughness = 0.5) => new T.MeshStandardMaterial({color, metalness, roughness});
  const skin = paint('#8f9ad0'), wing = paint('#6a75ab'), steel = paint('#dfe3f2', 0.7, 0.3), dark = paint('#39427e', 0.3, 0.5), ramPaint = paint('#5b6bd6', 0.3, 0.35);
  const add = (parent, geometry, material, x = 0, y = 0, z = 0) => {
    const m = new T.Mesh(geometry, material);
    m.position.set(x, y, z);
    parent.add(m);
    return m;
  };
  const alongX = (r, length) => new T.CylinderGeometry(r, r, length, 40).rotateZ(Math.PI / 2);
  const alongZ = (r, length) => new T.CylinderGeometry(r, r, length, 40).rotateX(Math.PI / 2);
  const extrude = (shape, depth) => new T.ExtrudeGeometry(shape, {depth, bevelEnabled: false, curveSegments: 32});

  // The fixed part of the wing ends in a hollow that follows the nose of the surface
  const w = new T.Shape();
  w.moveTo(-3.9, 0.62);
  w.quadraticCurveTo(-1.8, 0.66, -0.3, 0.47);
  w.absarc(0, 0, 0.56, 122 * DEG, 238 * DEG, false);
  w.quadraticCurveTo(-1.8, -0.62, -3.9, -0.56);
  w.closePath();
  add(scene, extrude(w, 1.7), wing, 0, 0, -1.8);

  // The surface turns about the hinge at the origin
  const profile = new T.Shape();
  profile.absarc(0, 0, 0.48, 84 * DEG, 276 * DEG, false);
  profile.lineTo(3.3, -0.03);
  profile.lineTo(3.3, 0.03);
  profile.closePath();
  const flapShape = extrude(profile, 1.7), surface = new T.Group();
  add(surface, flapShape, skin, 0, 0, -1.8);
  add(surface, alongZ(0.13, 0.75), steel, 0, 0, 0.12);
  const arm = new T.Shape();
  arm.absarc(0, 0, 0.24, 0, Math.PI, false);
  arm.absarc(0, -ARM, 0.15, Math.PI, 2 * Math.PI, false);
  arm.closePath();
  add(surface, extrude(arm, 0.12), dark, 0, 0, 0.06);
  add(surface, alongZ(0.07, 0.5), steel, 0, -ARM, 0.25);
  scene.add(surface);

  // The outline shows where the command puts the surface. It follows the edge of the surface
  const command = new T.Group(), line = new T.MeshBasicMaterial({color: '#ffffff', toneMapped: false});
  const corner = (px, py, z) => new T.Vector3(px, py, z), top = [0.05, 0.477], low = [0.05, -0.477], end = [3.3, 0.03], front = -0.08, back = -1.8;
  const stroke = (from, to) => add(command, new T.TubeGeometry(new T.LineCurve3(from, to), 1, 0.022, 8), line);
  stroke(corner(...top, front), corner(...end, front));
  stroke(corner(...low, front), corner(3.3, -0.03, front));
  stroke(corner(...end, front), corner(...end, back));
  stroke(corner(...top, back), corner(...end, back));
  scene.add(command);

  // The actuator: a fixed housing and the ram
  const Z = 0.36;
  add(scene, alongX(0.27, 1.6), dark, -2.75, -ARM, Z);
  add(scene, alongX(0.31, 0.12), steel, -1.95, -ARM, Z);
  add(scene, new T.BoxGeometry(0.3, 0.95, 0.3), dark, -3.2, -0.55, 0.05);
  const ram = new T.Group();
  add(ram, alongX(0.12, RAM_LENGTH), ramPaint, -0.42 - RAM_LENGTH / 2, 0, 0);
  add(ram, alongZ(0.12, 0.2), ramPaint, -0.42, 0, 0);
  scene.add(ram);
  const link = add(scene, alongX(0.06, 1), steel);

  // Text in the picture
  const label = (x, y) => {
    const c = document.createElement('canvas'), g = c.getContext('2d'), map = new T.CanvasTexture(c);
    c.width = 1024;
    c.height = 128;
    map.colorSpace = T.SRGBColorSpace;
    const m = add(scene, new T.PlaneGeometry(3.2, 0.4), new T.MeshBasicMaterial({map, transparent: true, toneMapped: false}), x, y, 0.4);
    let last;
    return text => {
      m.quaternion.copy(camera.quaternion);
      if (text === last) return;
      last = text;
      g.clearRect(0, 0, 1024, 128);
      g.font = '500 78px Inter, Arial, sans-serif';
      g.fillStyle = '#ffffff';
      g.textBaseline = 'middle';
      g.fillText(text, 4, 64);
      map.needsUpdate = true;
    };
  };
  const supply = label(-2.2, 1.12), key = label(2.1, 1.12);

  return {
    resize(width, height, ratio) {
      renderer.setPixelRatio(ratio);
      renderer.setSize(width, height, false);
      camera.aspect = width / height;
      // A single picture sits to the left of the value. Two pictures are centered
      const single = width > 700, x = single ? 0.6 : -0.3, d = (single ? 2.1 : 2.05) / Math.tan(12 * DEG);
      camera.position.set(x + d * 0.16, -0.2 + d * 0.2, d * 0.96);
      camera.lookAt(x, -0.2, 0);
      camera.updateProjectionMatrix();
    },
    draw(s) {
      const angle = s.angle * DEG, x = s.ram * MM;
      surface.rotation.z = angle;
      // The lever arm turns ram travel into angle, so a lag in mm is an angle of lag / arm
      command.rotation.z = angle + s.lag * MM / ARM;
      ram.position.set(x, -ARM, Z);
      const a = new T.Vector3(x - 0.42, -ARM, Z), b = new T.Vector3(Math.sin(angle) * ARM, -Math.cos(angle) * ARM, Z);
      link.position.copy(a).add(b).multiplyScalar(0.5);
      link.scale.x = a.distanceTo(b);
      link.rotation.z = Math.atan2(b.y - a.y, b.x - a.x);
      ramPaint.color.copy(CALM).lerp(FAIL, s.hit ? 1 : Math.max(0, Math.min(1, s.level)) * 0.5);
      supply(`Supply: ${Math.round(s.supply)} V`);
      key('White outline: command');
      renderer.render(scene, camera);
    }
  };
}
