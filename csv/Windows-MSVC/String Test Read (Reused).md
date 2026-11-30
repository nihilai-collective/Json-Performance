
----
### String Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/String%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/String%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1210.01 | 0.106214 | 429.771ms | 4215 | 2560 | 31873 | 3322.07 | 0.104541 | 2.49451 | 1(Win) | true |
| Glaze | 864.925 | 0.28814 | 557.326ms | 4215 | 40 | 7173.08 | 4647.5 | 0.0897344 | 3.48461 | 2(Loss) | true |
| simdjson (ondemand) | 707.856 | 0.115922 | 671.295ms | 4215 | 80 | 3466.77 | 5678.75 | 0.0660793 | 4.26423 | 3(Loss) | true |
