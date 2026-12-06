
----
### Bool Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Bool%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Bool%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2871.29 | 0.109876 | 32.8397ms | 905 | 80 | 8.72642 | 300.587 | 0.0457647 | 0.789903 | 1(Win) | true |
| Glaze | 2371.48 | 0.0536491 | 39.3138ms | 905 | 640 | 24.3985 | 363.939 | 0.0879353 | 0.971379 | 2(Loss) | true |
| simdjson (reflection) | 1246.85 | 0.0241767 | 72.603ms | 905 | 640 | 17.9242 | 692.203 | 0.108015 | 1.9134 | 3(Loss) | true |
| simdjson (ondemand) | 512.69 | 0.0428043 | 166.29ms | 905 | 80 | 41.5386 | 1683.42 | 0.108293 | 4.74994 | 4(Loss) | true |
