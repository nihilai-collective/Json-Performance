
----
### Minify Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/macOS-GCC/Minify%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Minify%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 7341.86 | 0.198286 | 6415.51ms | 466906 | 1280 | 1.85114e+07 | 60649 | 0.119849 | 1(Win) | true |
| simdjson (ondemand) | 6716.54 | 1.61612 | 6353.15ms | 466906 | 30 | 3.4438e+07 | 66295.5 | 0.410204 | 2(Loss) | true |
| Glaze | 1715.18 | 0.182238 | 7205.73ms | 466906 | 80 | 1.79064e+07 | 259610 | 0.0912972 | 3(Loss) | true |
