
----
### Double Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Double%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Double%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 655.068 | 0.0728011 | 981.568ms | 1811 | 1280 | 4715.74 | 2636.53 | 0.161368 | 7.95776 | 34.9685 | 7.24517 | 0.000780387 | 7.76505e-05 | 2.58835e-06 | 1(Win) | true |
| simdjson (ondemand) | 447.674 | 0.0612164 | 1103.67ms | 1811 | 2560 | 14278.7 | 3857.95 | 0.066871 | 11.5821 | 57.8603 | 11.5036 | 0.00102714 | 9.05922e-05 | 1.16476e-05 | 2(Loss) | true |
