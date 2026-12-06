
----
### String Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/String%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/String%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 612.24 | 0.430514 | 680.946ms | 4215 | 640 | 511336 | 6565.62 | 0.0619136 | 4.01743 | 1(Win) | true |
| Glaze | 446.307 | 0.225435 | 856.651ms | 4215 | 30 | 12367.8 | 9006.67 | 0.221566 | 5.53207 | 2(Loss) | true |
| simdjson (ondemand) | 367.099 | 0.427599 | 1120.02ms | 4215 | 40 | 87692.3 | 10950 | 0.121618 | 6.71586 | 3(Loss) | true |
