
----
### Double Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Double%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Double%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 2976.41 | 0.496937 | 762.29ms | 1811 | 640 | 5321.49 | 580.264 | 0.47302 | 1.88263 | 9.02043 | 2.46935 | 0.00137528 | 6.47087e-05 | 2.58835e-06 | 1(Win) | true |
| simdjson (stage-1) | 1243.36 | 0.0709353 | 841.153ms | 1811 | 2560 | 2485.49 | 1389.07 | 0.151156 | 4.27408 | 19.6405 | 4.73385 | 0.00100946 | 5.09042e-05 | 1.40202e-05 | 2(Loss) | true |
