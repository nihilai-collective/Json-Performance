
----
### String Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/macOS-GCC/String%20Test%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/String%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 817.774 | 0.184746 | 516.906ms | 4215 | 4890 | 403261 | 4915.46 | 0.480609 | 1(Win) | true |
| simdjson (reflection) | 784.247 | 0.627021 | 547.682ms | 4215 | 320 | 330525 | 5125.6 | 1.12058 | 2(Loss) | true |
| Glaze | 502.888 | 0.344182 | 807.898ms | 4215 | 2560 | 1.93762e+06 | 7993.3 | 0.365218 | 3(Loss) | true |
