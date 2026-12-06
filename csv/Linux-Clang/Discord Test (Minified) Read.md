
----
### Discord Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2345.57 | 0.216281 | 2306.51ms | 56369 | 640 | 1.57254e+06 | 22918.8 | 0.958914 | 1.05431 | 1(Win) | true |
| Jsonifier (two-stage) | 2046.91 | 0.198646 | 2666.1ms | 56369 | 320 | 870949 | 26262.8 | 0.0579577 | 1.20835 | 2(Loss) | true |
| Glaze | 1637.04 | 0.502583 | 3394.62ms | 56369 | 40 | 1.08953e+06 | 32838.4 | 0.086916 | 1.51119 | 3(Loss) | true |
| simdjson (ondemand) | 813.513 | 0.131696 | 6522.05ms | 56369 | 320 | 2.42352e+06 | 66080.9 | 0.0082326 | 3.04215 | 4(Loss) | true |
