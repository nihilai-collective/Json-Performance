
----
### Discord Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2484.51 | 0.153161 | 2165.69ms | 56369 | 2560 | 2.81149e+06 | 21637.2 | 0.184242 | 0.995285 | 1(Win) | true |
| Jsonifier (two-stage) | 2061.82 | 0.0610078 | 2651.44ms | 56369 | 4890 | 1.23725e+06 | 26072.9 | 0.315702 | 1.19955 | 2(Loss) | true |
| simdjson (reflection) | 1731.69 | 0.166875 | 3185.04ms | 56369 | 320 | 858760 | 31043.4 | 0.0134104 | 1.42853 | 3(Loss) | true |
| Glaze | 1602.1 | 0.0959126 | 3337.97ms | 56369 | 1280 | 1.32576e+06 | 33554.6 | 0.0605398 | 1.54417 | 4(Loss) | true |
| simdjson (ondemand) | 1486.62 | 0.0806279 | 3669.13ms | 56369 | 2560 | 2.17615e+06 | 36160.9 | 0.152897 | 1.6642 | 5(Loss) | true |
