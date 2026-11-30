
----
### String Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/macOS-GCC/String%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/String%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1726.69 | 1.16575 | 344.222ms | 4215 | 320 | 235681 | 2328 | 0.344828 | 1(Win) | true |
| Glaze | 1040.95 | 0.67705 | 511.336ms | 4215 | 320 | 218739 | 3861.6 | 0.814536 | 2(Loss) | true |
| simdjson (reflection) | 795.789 | 0.366789 | 582.213ms | 4215 | 4890 | 1.67858e+06 | 5051.26 | 2.22951 | 3(Loss) | true |
| simdjson (ondemand) | 668.919 | 0.469567 | 732.338ms | 4215 | 4890 | 3.8936e+06 | 6009.3 | 2.72595 | 4(Loss) | true |
