
----
### Stream Formats Large Test (Comma-Separated) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Stream%20Formats%20Large%20Test%20%28Comma-Separated%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Stream%20Formats%20Large%20Test%20%28Comma-Separated%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Stream%20Formats%20Large%20Test%20%28Comma-Separated%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 20140.3 | 0.111618 | 9832.91ms | 16197085 | 320 | 2.34511e+08 | 766957 | 0.0949822 | 0.251393 | 1.17427 | 0.0719474 | 7.08434e-05 | 0.0157206 | 0.00026293 | 1(Win) | true |
| simdjson (ondemand) | 17045.2 | 0.113555 | 5769.39ms | 16197085 | 320 | 3.38866e+08 | 906221 | 0.214604 | 0.296876 | 1.32914 | 0.0888034 | 0.000109645 | 0.0157498 | 0.000258414 | 2(Loss) | true |
