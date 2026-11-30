
----
### Google Maps Response Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3680.86 | 0.0987311 | 270.276ms | 9378 | 40 | 230.192 | 2429.75 | 0.0514721 | 0.664891 | 1(Win) | true |
| Jsonifier (two-stage) | 3382.73 | 0.275864 | 284.05ms | 9378 | 2560 | 136181 | 2643.89 | 0.0238996 | 0.724197 | 2(Loss) | true |
| Glaze | 2561.67 | 0.0651295 | 370.611ms | 9378 | 30 | 155.114 | 3491.3 | 0.0677416 | 0.958701 | 3(Loss) | true |
| simdjson (ondemand) | 2061.45 | 0.134141 | 455.154ms | 9378 | 4890 | 165619 | 4338.48 | 0.156352 | 1.19269 | 4(Loss) | true |
