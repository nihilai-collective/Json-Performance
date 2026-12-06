
----
### Bool Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Bool%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Bool%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 2116.46 | 0.131572 | 745.636ms | 905 | 2560 | 736.959 | 407.791 | 0.00258641 | 2.69315 | 12.0321 | 2.71492 | 0.00111102 | 0.000164883 | 1.59703e-05 | 1(Win) | true |
| simdjson (stage-1) | 1082.54 | 0.0521322 | 784.561ms | 905 | 4890 | 844.761 | 797.272 | 0.0314571 | 5.02742 | 28.1934 | 6.00553 | 0.00111266 | 0.000149363 | 1.01685e-05 | 2(Loss) | true |
