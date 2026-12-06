
----
### Random Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1700.84 | 0.0451852 | 1175.95ms | 8051 | 2560 | 10651.4 | 4514.26 | 0.130278 | 3.02666 | 12.6152 | 2.26196 | 0.00167972 | 6.34626e-05 | 2.95965e-05 | 1(Win) | true |
| simdjson (ondemand) | 1612.9 | 0.0350628 | 1197.84ms | 8051 | 4890 | 13623.4 | 4760.38 | 0.0945073 | 3.20469 | 12.589 | 2.07701 | 0.00276852 | 9.70551e-05 | 4.95055e-05 | 2(Loss) | true |
