
----
### Bool Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/macOS-GCC/Bool%20Test%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Bool%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2416.61 | 1.92736 | 41.6771ms | 905 | 4890 | 231697 | 357.144 | 0.322758 | 1(Win) | true |
| Glaze | 1586.12 | 1.35177 | 60.023ms | 905 | 4890 | 264569 | 544.144 | 0.674185 | 2(Loss) | true |
| simdjson (reflection) | 993.411 | 1.56983 | 94.091ms | 905 | 640 | 119049 | 868.8 | 0.366972 | 3(Loss) | true |
| simdjson (ondemand) | 410.94 | 0.393376 | 209.143ms | 905 | 4890 | 333783 | 2100.25 | 0.405584 | 4(Loss) | true |
