
----
### Int64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Int64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Int64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1726.18 | 0.127242 | 74.227ms | 1313 | 30 | 25.5586 | 725.4 | 0.00459495 | 1.38274 | 1(Win) | true |
| simdjson (reflection) | 1033.89 | 0.0868894 | 157.47ms | 1313 | 30 | 33.223 | 1211.13 | 0.255305 | 2.34699 | 2(Loss) | true |
| Glaze | 945.523 | 0.0374595 | 136.603ms | 1313 | 160 | 39.3757 | 1324.32 | 0.0419851 | 2.56577 | 3(Loss) | true |
| simdjson (ondemand) | 351.534 | 0.0747443 | 367.563ms | 1313 | 30 | 212.654 | 3562.03 | 0.0738732 | 6.99327 | 4(Loss) | true |
