
----
### Random Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2480.43 | 0.0560974 | 313.095ms | 8051 | 40 | 120.613 | 3095.45 | 0.122372 | 0.989327 | 1(Win) | true |
| Jsonifier (two-stage) | 2311.24 | 0.119265 | 339.531ms | 8051 | 30 | 470.93 | 3322.03 | 0.18396 | 1.06236 | 2(Loss) | true |
| simdjson (reflection) | 2005.18 | 0.106539 | 384.617ms | 8051 | 30 | 499.266 | 3829.1 | 0.0174136 | 1.22555 | 3(Loss) | true |
| simdjson (ondemand) | 1805.51 | 0.122939 | 429.706ms | 8051 | 80 | 2186.61 | 4252.55 | 0.250476 | 1.36192 | 4(Loss) | true |
| Glaze | 1586.68 | 0.173627 | 497.936ms | 8051 | 40 | 2823.69 | 4839.05 | 0.0808733 | 1.55164 | 5(Loss) | true |
