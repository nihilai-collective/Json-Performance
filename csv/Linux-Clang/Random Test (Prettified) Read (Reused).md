
----
### Random Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2548.13 | 0.0436647 | 8874.52ms | 728486 | 1280 | 1.81414e+07 | 272646 | 0.0455769 | 0.971533 | 1(Win) | true |
| Jsonifier | 2535.89 | 0.227238 | 8930.68ms | 728486 | 30 | 1.16269e+07 | 273962 | 0.407403 | 0.976223 | 2(Loss) | true |
| Glaze | 1664.29 | 0.040524 | 6173.64ms | 728486 | 640 | 1.83141e+07 | 417437 | 0.193975 | 1.48753 | 3(Loss) | true |
| simdjson (ondemand) | 1529.16 | 0.0919221 | 6754.69ms | 728486 | 160 | 2.79058e+07 | 454325 | 0.0800711 | 1.61897 | 4(Loss) | true |
