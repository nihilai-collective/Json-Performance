
----
### Discord Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Discord%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Discord%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier (two-stage) | 1954.54 | 0.0751158 | 4246.18ms | 83958 | 2560 | 2.42403e+06 | 40965.5 | 0.198553 | 1(Win) | true |
| Jsonifier | 1776.07 | 0.258325 | 4536.77ms | 83958 | 2560 | 3.472e+07 | 45082 | 0.637551 | 2(Loss) | true |
| Glaze STATISTICAL TIE | 1617.21 | 0.387178 | 4910.53ms | 83958 | 640 | 2.35176e+07 | 49510.4 | 1.52064 | 3(Tie) | true |
| simdjson (reflection) STATISTICAL TIE | 1613.1 | 0.0547287 | 5058.16ms | 83958 | 4890 | 3.60864e+06 | 49636.6 | 0.207778 | 3(Tie) | true |
| simdjson (ondemand) | 1434.22 | 0.0639657 | 5755.44ms | 83958 | 4890 | 6.23587e+06 | 55827.3 | 0.104825 | 5(Loss) | true |
