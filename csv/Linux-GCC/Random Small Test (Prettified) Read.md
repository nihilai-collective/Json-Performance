
----
### Random Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2692.64 | 0.249635 | 287.762ms | 8051 | 2560 | 129716 | 2851.49 | 0.0858053 | 0.910818 | 1(Win) | true |
| Jsonifier (two-stage) | 2122.06 | 0.188414 | 366.996ms | 8051 | 2560 | 118973 | 3618.19 | 0.134867 | 1.15799 | 2(Loss) | true |
| simdjson (reflection) | 2078.57 | 0.104891 | 374.704ms | 8051 | 30 | 450.369 | 3693.9 | 0 | 1.18217 | 3(Loss) | true |
| simdjson (ondemand) | 1855.24 | 0.149332 | 418.445ms | 8051 | 30 | 1145.84 | 4138.57 | 0.031402 | 1.32588 | 4(Loss) | true |
| Glaze | 1622.81 | 0.309501 | 489.015ms | 8051 | 640 | 137237 | 4731.33 | 0.0128482 | 1.51707 | 5(Loss) | true |
