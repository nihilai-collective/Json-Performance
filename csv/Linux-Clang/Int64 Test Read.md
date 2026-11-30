
----
### Int64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Int64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Int64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 1565.19 | 0.214287 | 809.071ms | 1313 | 2560 | 7523.66 | 800.016 | 0.0402009 | 3.39567 | 16.9756 | 2.92232 | 0.00122513 | 0.000189511 | 5.47411e-05 | 1(Win) | true |
| Glaze | 988.26 | 0.31286 | 858.131ms | 1313 | 40 | 628.562 | 1267.05 | 0.40742 | 5.37281 | 26.9345 | 3.62529 | 0.00171363 | 7.61615e-05 | 0 | 2(Loss) | true |
| simdjson (ondemand) | 362.492 | 0.241458 | 1079.19ms | 1313 | 320 | 22262.2 | 3454.35 | 0.0141146 | 14.1146 | 56.8324 | 11.0685 | 0.00135187 | 0.00125904 | 0.000918698 | 3(Loss) | true |
