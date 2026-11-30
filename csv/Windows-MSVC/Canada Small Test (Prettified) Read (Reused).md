
----
### Canada Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 1346.25 | 0.154257 | 1022.43ms | 11579 | 40 | 6403.85 | 8202.5 | 0.212895 | 1.83223 | 1(Win) | true |
| Jsonifier | 1285.28 | 0.377332 | 1063.98ms | 11579 | 1280 | 1.34525e+06 | 8591.56 | 0.0327463 | 1.91947 | 2(Loss) | true |
| simdjson (ondemand) | 407.288 | 0.325747 | 2914.18ms | 11579 | 160 | 1.24802e+06 | 27112.5 | 0.0184383 | 6.07308 | 3(Loss) | true |
| Glaze | 351.614 | 0.0979205 | 3361.79ms | 11579 | 4890 | 4.62452e+06 | 31405.5 | 0.296352 | 7.03423 | 4(Loss) | true |
