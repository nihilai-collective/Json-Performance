
----
### Int64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Int64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Int64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 995.023 | 0.173771 | 127.94ms | 1313 | 1280 | 6121.09 | 1258.44 | 0 | 3.00933 | 1(Win) | true |
| Glaze | 354.975 | 0.0628345 | 355.271ms | 1313 | 2560 | 12576.8 | 3527.5 | 0.22319 | 8.5167 | 2(Loss) | true |
| simdjson (ondemand) | 320.82 | 0.108461 | 393.94ms | 1313 | 1280 | 22938.3 | 3903.05 | 0.0020016 | 9.42427 | 3(Loss) | true |
