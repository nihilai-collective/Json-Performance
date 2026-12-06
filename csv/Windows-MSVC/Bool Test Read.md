
----
### Bool Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Bool%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Bool%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 509.189 | 0.254925 | 178.933ms | 905 | 80 | 1493.67 | 1695 | 0.14771 | 4.76691 | 1(Win) | true |
| Glaze | 417.528 | 0.430999 | 212.304ms | 905 | 1280 | 101599 | 2067.11 | 0.322287 | 5.83911 | 2(Loss) | true |
| simdjson (ondemand) | 140.48 | 0.0908455 | 647.033ms | 905 | 80 | 2492.09 | 6143.75 | 0.101626 | 17.5094 | 3(Loss) | true |
