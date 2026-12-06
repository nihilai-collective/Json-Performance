
----
### Int64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/macOS-GCC/Int64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Int64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 962.825 | 0.535916 | 124.734ms | 1313 | 4890 | 237541 | 1300.52 | 1.02573 | 1(Win) | true |
| Glaze | 843.805 | 0.497562 | 152.4ms | 1313 | 4890 | 266594 | 1483.96 | 0.744221 | 2(Loss) | true |
| simdjson (reflection) | 607.562 | 0.319276 | 210.55ms | 1313 | 4890 | 211734 | 2060.98 | 0.078385 | 3(Loss) | true |
| simdjson (ondemand) | 311.053 | 0.553918 | 443.549ms | 1313 | 80 | 39777.9 | 4025.6 | 0.631912 | 4(Loss) | true |
