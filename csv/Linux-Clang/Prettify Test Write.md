
----
### Prettify Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Prettify%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Prettify%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Prettify%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 5384.26 | 0.117167 | 6258.98ms | 699405 | 2560 | 5.39327e+07 | 123880 | 0.803751 | 0.459711 | 1(Win) | true |
| Glaze | 3702.31 | 0.123353 | 9493.7ms | 699405 | 640 | 3.16076e+07 | 180159 | 0.276246 | 0.668589 | 2(Loss) | true |
| simdjson (ondemand) | 2417.03 | 0.168186 | 7771.16ms | 767297 | 160 | 4.14821e+07 | 302748 | 0.207789 | 1.02416 | 3(Loss) | true |
