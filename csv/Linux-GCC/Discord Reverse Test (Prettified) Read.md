
----
### Discord Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 935.497 | 0.0275478 | 9296.63ms | 83958 | 4890 | 2.71845e+06 | 85589.4 | 0.282428 | 5.39965 | 24.1256 | 5.05893 | 0.00755519 | 6.32754e-05 | 4.46981e-05 | 1(Win) | true |
| simdjson (ondemand) | 294.625 | 0.0854383 | 7138.14ms | 83958 | 320 | 1.7252e+07 | 271764 | 0.0674142 | 17.1512 | 89.3306 | 18.9132 | 0.0222738 | 6.67745e-05 | 4.86478e-05 | 2(Loss) | true |
