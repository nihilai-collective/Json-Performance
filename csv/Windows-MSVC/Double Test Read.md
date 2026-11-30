
----
### Double Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Double%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Double%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 897.015 | 0.1201 | 196.226ms | 1811 | 2560 | 13688.8 | 1925.39 | 0.33792 | 3.35295 | 1(Win) | true |
| Glaze | 498.218 | 0.123736 | 350.385ms | 1811 | 640 | 11775.3 | 3466.56 | 0.144443 | 6.06863 | 2(Loss) | true |
| simdjson (ondemand) | 336.34 | 0.148737 | 523.018ms | 1811 | 40 | 2333.33 | 5135 | 0.226684 | 9.01133 | 3(Loss) | true |
