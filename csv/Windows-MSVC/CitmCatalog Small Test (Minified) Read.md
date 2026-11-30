
----
### CitmCatalog Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 654.512 | 0.289679 | 478.979ms | 3223 | 4890 | 904956 | 4696.16 | 0.0296031 | 3.73547 | 1(Win) | true |
| Jsonifier (two-stage) | 576.317 | 0.328266 | 557.622ms | 3223 | 30 | 9195.4 | 5333.33 | 0.187852 | 4.24298 | 2(Loss) | true |
| Glaze | 420.19 | 0.205058 | 750.078ms | 3223 | 40 | 9000 | 7315 | 0.0683995 | 5.84435 | 3(Loss) | true |
| simdjson (ondemand) | 379.234 | 0.142073 | 853.629ms | 3223 | 80 | 10607.6 | 8105 | 0 | 6.50182 | 4(Loss) | true |
