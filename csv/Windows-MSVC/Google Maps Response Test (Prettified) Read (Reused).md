
----
### Google Maps Response Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2141.38 | 0.094187 | 1285.08ms | 25388 | 30 | 3402.3 | 11306.7 | 0 | 1.15383 | 1(Win) | true |
| Jsonifier (two-stage) | 2020.37 | 0.210955 | 1349.35ms | 25388 | 2560 | 1.63611e+06 | 11983.9 | 1.03198 | 1.22217 | 2(Loss) | true |
| Glaze | 1440.61 | 0.14245 | 1865.37ms | 25388 | 30 | 17195.4 | 16806.7 | 0.17882 | 1.71558 | 3(Loss) | true |
| simdjson (ondemand) | 1325.16 | 0.118355 | 1980.05ms | 25388 | 4890 | 2.28669e+06 | 18270.9 | 0.718171 | 1.86535 | 4(Loss) | true |
