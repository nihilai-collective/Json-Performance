
----
### CitmCatalog Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1556.2 | 0.113403 | 430.508ms | 5839 | 2560 | 42154.1 | 3578.28 | 0.00655036 | 1.94017 | 1(Win) | true |
| Jsonifier (two-stage) | 1547.39 | 0.156863 | 432.489ms | 5839 | 4890 | 155821 | 3598.65 | 0.23235 | 1.95047 | 2(Loss) | true |
| simdjson (ondemand) | 1248.54 | 0.270778 | 504.767ms | 5839 | 320 | 46670.8 | 4460 | 0.0140154 | 2.42225 | 3(Loss) | true |
| Glaze | 1218.45 | 0.0675346 | 519.9ms | 5839 | 4890 | 46582.3 | 4570.14 | 0.243047 | 2.48433 | 4(Loss) | true |
