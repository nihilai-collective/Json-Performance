
----
### Int64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Int64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Int64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 822.109 | 0.15499 | 160.199ms | 1313 | 320 | 1783.31 | 1523.12 | 0.0820008 | 2.95147 | 1(Win) | true |
| Glaze | 327.634 | 0.0888634 | 377.856ms | 1313 | 160 | 1845.52 | 3821.88 | 0.0816993 | 7.46634 | 2(Loss) | true |
| simdjson (ondemand) | 255.041 | 0.201402 | 503.553ms | 1313 | 4890 | 478131 | 4909.69 | 0.141939 | 9.63822 | 3(Loss) | true |
