
----
### Apache Builds Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2068.75 | 0.0350845 | 6515.09ms | 124597 | 4890 | 1.98583e+06 | 57438.2 | 0.170052 | 2.42411 | 10.6495 | 2.16457 | 0.00748476 | 1.66689e-05 | 8.50841e-06 | 1(Win) | true |
| Jsonifier (two-stage) | 1727.9 | 0.0367539 | 7638.24ms | 124597 | 4890 | 3.12388e+06 | 68768.4 | 0.0930303 | 2.89761 | 13.0482 | 2.31614 | 0.0108878 | 2.40908e-05 | 1.3104e-05 | 2(Loss) | true |
| Glaze | 1626.6 | 0.0638969 | 8070.87ms | 124597 | 1280 | 2.78883e+06 | 73051.1 | 0.0212424 | 3.08968 | 13.9376 | 2.77049 | 0.0142142 | 1.3644e-05 | 7.1355e-06 | 3(Loss) | true |
| simdjson (ondemand) | 1560.89 | 0.0566095 | 8366.5ms | 124597 | 4890 | 9.08153e+06 | 76126.4 | 0.093229 | 3.21164 | 13.1636 | 2.39546 | 0.00875665 | 2.65855e-05 | 1.37884e-05 | 4(Loss) | true |
