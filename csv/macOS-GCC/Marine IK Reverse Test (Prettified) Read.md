
----
### Marine IK Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1912.62 | 0.718146 | 5592.83ms | 7351818 | 80 | 5.54434e+10 | 3.66579e+06 | 0.772181 | 1(Win) | true |
| simdjson (reflection) | 1871.88 | 0.718755 | 5657.92ms | 7351818 | 80 | 5.79806e+10 | 3.74555e+06 | 0.416858 | 2(Loss) | true |
| Jsonifier (two-stage) | 1799.81 | 0.500016 | 5674.95ms | 7351818 | 30 | 1.13821e+10 | 3.89553e+06 | 3.48276 | 3(Loss) | true |
| simdjson (ondemand) | 1640.31 | 0.410908 | 6459.66ms | 7351818 | 80 | 2.46784e+10 | 4.27434e+06 | 0.176222 | 4(Loss) | true |
| Glaze | 1383.69 | 1.62512 | 7528.29ms | 7351818 | 30 | 2.03426e+11 | 5.06708e+06 | 0.626673 | 5(Loss) | true |
