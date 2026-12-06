
----
### Discord Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1983.44 | 0.0756296 | 4726.63ms | 83958 | 160 | 149139 | 40368.6 | 0.11382 | 2.54898 | 10.9725 | 2.00498 | 0.00456731 | 6.62534e-06 | 9.67746e-07 | 1(Win) | true |
| simdjson (ondemand) | 1703.08 | 0.0207404 | 5425.48ms | 83958 | 4890 | 464942 | 47014.1 | 0.00989777 | 2.98296 | 11.8125 | 1.92954 | 0.010789 | 2.46788e-05 | 1.15186e-05 | 2(Loss) | true |
