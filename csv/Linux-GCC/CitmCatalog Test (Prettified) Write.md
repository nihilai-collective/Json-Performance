
----
### CitmCatalog Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 27489.5 | 0.161394 | 5100.1ms | 1439562 | 320 | 2.07898e+06 | 49941.7 | 0.160124 | 0.0900141 | 1(Win) | true |
| Glaze | 5554.26 | 0.188011 | 6509.51ms | 1439584 | 40 | 8.6387e+06 | 247178 | 0.171068 | 0.445689 | 2(Loss) | true |
| simdjson (reflection) | 601.853 | 0.253304 | 6986.71ms | 1439562 | 80 | 2.67087e+09 | 2.28108e+06 | 0.625906 | 4.11357 | 3(Loss) | true |
