
----
### Random Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2635.32 | 0.197729 | 294.774ms | 8051 | 4890 | 162287 | 2913.52 | 0.171036 | 0.930576 | 1(Win) | true |
| Jsonifier (two-stage) | 2236.83 | 0.348958 | 351.098ms | 8051 | 640 | 91825.1 | 3432.55 | 0.095866 | 1.09771 | 2(Loss) | true |
| Glaze | 1551.65 | 0.180192 | 497.785ms | 8051 | 4890 | 388774 | 4948.32 | 0.412352 | 1.58667 | 3(Loss) | true |
| simdjson (ondemand) | 1281.16 | 0.168375 | 601.012ms | 8051 | 4890 | 497920 | 5993.03 | 0.315106 | 1.92328 | 4(Loss) | true |
