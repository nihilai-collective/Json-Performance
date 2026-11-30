
----
### Double Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Double%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Double%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 1197.19 | 0.159031 | 868.112ms | 1811 | 640 | 3368.62 | 1442.63 | 0.00119139 | 4.33915 | 18.624 | 3.54776 | 0.00111472 | 3.70997e-05 | 5.1767e-06 | 1(Win) | true |
| Glaze | 1091.34 | 0.0878394 | 878.307ms | 1811 | 1280 | 2473.47 | 1582.55 | 0.00834223 | 4.74101 | 24.7974 | 3.4804 | 0.00105691 | 7.1611e-05 | 1.68243e-05 | 2(Loss) | true |
| simdjson (ondemand) | 437.772 | 0.0598082 | 1119.8ms | 1811 | 1280 | 7126.45 | 3945.21 | 0.0118037 | 11.6299 | 56.7847 | 11.2662 | 0.0015392 | 7.46307e-05 | 1.81184e-05 | 3(Loss) | true |
| simdjson (reflection) | 427.05 | 0.0519662 | 1126.77ms | 1811 | 2560 | 11307.3 | 4044.26 | 0.0110412 | 11.9506 | 59.0812 | 11.6941 | 0.000618184 | 8.6494e-05 | 2.13539e-05 | 4(Loss) | true |
