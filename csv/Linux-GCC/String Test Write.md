
----
### String Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/String%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/String%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1736.66 | 0.119887 | 236.664ms | 4215 | 80 | 616.031 | 2314.64 | 0.0253755 | 1.40923 | 1(Win) | true |
| simdjson (reflection) | 1569.96 | 0.0647318 | 273.022ms | 4215 | 320 | 879.033 | 2560.41 | 0.127259 | 1.56121 | 2(Loss) | true |
| Glaze | 951.338 | 0.0583328 | 415.964ms | 4215 | 40 | 243.003 | 4225.35 | 0.491117 | 2.58639 | 3(Loss) | true |
