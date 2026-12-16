- Como compilar tudo (CLI + GUI):

  ```bash
  cmake -B build -DCONSTRUIR_GUI=ON
  cmake --build build
  ```

- Como compilar sem Qt (apenas Núcleo + CLI):

```bash
  cmake -B build_sem_qt -DCONSTRUIR_GUI=OFF
  cmake --build build_sem_qt
```

- Nomes dos executáveis gerados: app_cli e app_gui