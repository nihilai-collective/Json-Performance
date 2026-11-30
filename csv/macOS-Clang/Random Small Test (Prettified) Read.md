
----
### Random Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Random%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Random%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1914.24 | 0.0222974 | 405.658ms | 8051 | 640 | 511.911 | 4011 | 0.00814233 | 1(Win) | true |
| Jsonifier (two-stage) | 1724.83 | 0.110572 | 448.617ms | 8051 | 30 | 726.809 | 4451.47 | 0.0329588 | 2(Loss) | true |
| Glaze | 1265.84 | 0.0708927 | 614.063ms | 8051 | 4890 | 90418.4 | 6065.59 | 0.0208915 | 3(Loss) | true |
| simdjson (ondemand) | 1003.56 | 0.0716816 | 799.079ms | 8051 | 320 | 9624.48 | 7650.78 | 0.152285 | 4(Loss) | true |
