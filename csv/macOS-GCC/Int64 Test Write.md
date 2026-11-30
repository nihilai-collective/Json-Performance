
----
### Int64 Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/macOS-GCC/Int64%20Test%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Int64%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 838.135 | 1.34609 | 145.045ms | 1313 | 640 | 258839 | 1494 | 3.4626 | 1(Win) | true |
| simdjson (reflection) | 258.287 | 0.945654 | 518.613ms | 1313 | 80 | 168143 | 4848 | 0.590551 | 2(Loss) | true |
| Glaze | 163.896 | 0.242853 | 795.523ms | 1313 | 4890 | 1.6834e+06 | 7640.06 | 0.148265 | 3(Loss) | true |
