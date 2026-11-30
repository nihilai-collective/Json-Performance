
----
### Apache Builds Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2353.38 | 0.170068 | 6377.57ms | 124597 | 640 | 4.71909e+06 | 50491.2 | 0.406162 | 1.05145 | 1(Win) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 2209.48 | 0.382755 | 6699.37ms | 124597 | 80 | 3.38975e+06 | 53779.7 | 0.044344 | 1.11995 | 2(Tie) | true |
| simdjson (reflection) STATISTICAL TIE | 2189.78 | 0.280708 | 6474.98ms | 124597 | 160 | 3.71232e+06 | 54263.5 | 0.371015 | 1.13003 | 2(Tie) | true |
| simdjson (ondemand) | 2163.74 | 0.10309 | 6695.83ms | 124597 | 1280 | 4.10252e+06 | 54916.4 | 0.413415 | 1.14365 | 4(Loss) | true |
| Glaze | 2040.72 | 0.107179 | 7031.07ms | 124597 | 1280 | 4.98514e+06 | 58226.9 | 0.0610365 | 1.21262 | 5(Loss) | true |
