
----
### String Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/macOS-GCC/String%20Test%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/String%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| simdjson (reflection) | 763.628 | 1.51167 | 566.088ms | 4215 | 640 | 4.05251e+06 | 5264 | 0.78113 | 1(Win) | true |
| Jsonifier | 731.34 | 0.614704 | 572.464ms | 4215 | 640 | 730581 | 5496.4 | 3.69358 | 2(Loss) | true |
| Glaze | 523.621 | 2.3274 | 841.73ms | 4215 | 160 | 5.10768e+06 | 7676.8 | 0.167015 | 3(Loss) | true |
