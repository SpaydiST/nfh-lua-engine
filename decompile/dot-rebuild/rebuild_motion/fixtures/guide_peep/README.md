# Проекция Guide для headless проверки Peep

Оба файла созданы по полям JSON `script#model` приватного
`decompile/Game-guide.html` (Git blob `c797d130e620971874e1452005cf217f8dba3c1f`).
Это не байты оригинальных XML.

- `level.xml`: поле `levels[id=level_peep]`. Проецируются комнаты,
  пути и сохранённые в индексе размещения. Peep имеет псевдоним level13.
- `generic_objects.xml`: определения actor из
  `rows[source=generic/objects.xml]` и их прямые дочерние speed-строки.
  Исходный BND-файл по индексу: `gamedata.bnd`, его запись
  `generic/objects.xml` имеет SHA-256
  `23fea202742651cf1f392d2c25aa572113a41483b7997c606ed88b4b3b9458fb`;
  это не SHA проекции. В `level_peep/objects.xml` по индексу вообще
  нет определений actor, так что выбор generic для Peep не требует
  угадывать приоритет дубликатов.

Проекции соответствуют полям примеров в соседних
`rebuild_loader/export_guide_fixture.py` и
`rebuild_assetmap/export_asset_projection.py` (для generic оставлены
только актёры). Тест передаёт их в обычные парсеры, а не задаёт значения
скоростей в коде. Клик, начальное состояние анимации и ожидаемый итог
заданы тестом явно.
