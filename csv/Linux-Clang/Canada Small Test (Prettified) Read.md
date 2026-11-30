
----
### Canada Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 1866.12 | 0.0829344 | 609.56ms | 11579 | 30 | 722.524 | 5917.4 | 0.0236646 | 1.32062 | 1(Win) | true |
| Jsonifier | 1740.38 | 0.133214 | 634.553ms | 11579 | 4890 | 349354 | 6344.94 | 0.403136 | 1.41617 | 2(Loss) | true |
| simdjson (ondemand) | 1665.88 | 0.240088 | 674.744ms | 11579 | 1280 | 324197 | 6628.7 | 0.161312 | 1.47886 | 3(Loss) | true |
| Glaze | 1487.73 | 0.113855 | 746.728ms | 11579 | 4890 | 349224 | 7422.43 | 0.209444 | 1.65786 | 4(Loss) | true |
