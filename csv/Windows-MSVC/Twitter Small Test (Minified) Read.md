
----
### Twitter Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1450.56 | 0.189604 | 202.97ms | 2889 | 160 | 2075.08 | 1899.38 | 0.22981 | 1.67782 | 1(Win) | true |
| simdjson (ondemand) STATISTICAL TIE | 1179.83 | 0.232783 | 236.583ms | 2889 | 4890 | 144499 | 2335.21 | 0.101105 | 2.06568 | 2(Tie) | true |
| Glaze STATISTICAL TIE | 1179.63 | 0.283879 | 246.303ms | 2889 | 4890 | 214971 | 2335.62 | 0.177541 | 2.06933 | 2(Tie) | true |
| Jsonifier (two-stage) | 1163.42 | 0.334252 | 242.164ms | 2889 | 4890 | 306392 | 2368.16 | 0.210881 | 2.09951 | 4(Loss) | true |
