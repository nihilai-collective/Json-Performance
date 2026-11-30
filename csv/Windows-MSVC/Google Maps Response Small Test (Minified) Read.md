
----
### Google Maps Response Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1044.66 | 0.398398 | 439.858ms | 4390 | 1280 | 326306 | 4007.66 | 0.268295 | 2.35239 | 1(Win) | true |
| Jsonifier (two-stage) | 912.617 | 0.112221 | 477.338ms | 4390 | 80 | 2120.25 | 4587.5 | 0.0545256 | 2.69646 | 2(Loss) | true |
| Glaze | 750.24 | 0.258143 | 578.782ms | 4390 | 4890 | 1.01475e+06 | 5580.39 | 0.199139 | 3.28153 | 3(Loss) | true |
| simdjson (ondemand) | 536.275 | 0.298553 | 809.021ms | 4390 | 1280 | 695355 | 7806.88 | 0.137909 | 4.59801 | 4(Loss) | true |
