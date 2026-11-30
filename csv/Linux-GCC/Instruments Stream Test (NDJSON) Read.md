
----
### Instruments Stream Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Stream%20Test%20%28NDJSON%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Stream%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Stream%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1863.41 | 0.033111 | 7024.61ms | 4197496 | 160 | 8.09517e+07 | 2.14823e+06 | 0.108058 | 2.71024 | 13.9709 | 2.72545 | 0.000556223 | 0.0815142 | 0.00166226 | 1(Win) | true |
| simdjson (ondemand) | 1589.59 | 0.0802638 | 8156.63ms | 4197496 | 80 | 3.26845e+08 | 2.51829e+06 | 0.334555 | 3.16082 | 16.4593 | 2.64852 | 0.00446855 | 0.0807955 | 0.00263395 | 2(Loss) | true |
