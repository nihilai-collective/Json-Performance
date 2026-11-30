
----
### Bool Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Bool%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Bool%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2420.76 | 0.0893522 | 38.2345ms | 905 | 320 | 32.4755 | 356.531 | 0.0368266 | 0.945711 | 1(Win) | true |
| simdjson (reflection) | 260.216 | 0.0741749 | 342.935ms | 905 | 80 | 484.209 | 3316.76 | 0.252766 | 9.44239 | 2(Loss) | true |
| Glaze | 199.348 | 0.403171 | 438.709ms | 905 | 320 | 97499.1 | 4329.48 | 0.439295 | 12.3437 | 3(Loss) | true |
