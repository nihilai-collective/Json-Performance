
----
### String Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/String%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/String%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1609.05 | 0.112838 | 255.111ms | 4215 | 160 | 1271.42 | 2498.2 | 0.340399 | 1.52249 | 1(Win) | true |
| simdjson (reflection) | 1497.82 | 0.294103 | 277.941ms | 4215 | 30 | 1868.96 | 2683.73 | 0.249029 | 1.63625 | 2(Loss) | true |
| Glaze | 1017.1 | 0.473701 | 409.566ms | 4215 | 320 | 112156 | 3952.14 | 0.18648 | 2.41783 | 3(Loss) | true |
