
----
### Random Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3187.93 | 0.0881054 | 297.053ms | 8051 | 30 | 135.085 | 2408.47 | 0.0594769 | 0.768037 | 1(Win) | true |
| Jsonifier (two-stage) | 2770.66 | 0.154101 | 329.231ms | 8051 | 4890 | 89176.8 | 2771.19 | 0.0858629 | 0.884461 | 2(Loss) | true |
| Glaze | 1949.53 | 0.0837045 | 445.281ms | 8051 | 40 | 434.708 | 3938.4 | 0.0524473 | 1.26124 | 3(Loss) | true |
| simdjson (ondemand) | 1460.73 | 0.070807 | 581.805ms | 8051 | 80 | 1108.16 | 5256.3 | 0.129059 | 1.68538 | 4(Loss) | true |
