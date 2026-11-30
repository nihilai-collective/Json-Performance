
----
### Discord Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Discord%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Discord%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2367.98 | 1.11957 | 3771ms | 83958 | 160 | 2.29292e+07 | 33813 | 4.33623 | 1(Win) | true |
| Jsonifier (two-stage) | 1955.83 | 0.97384 | 3941.78ms | 83958 | 80 | 1.27154e+07 | 40938.5 | 0.167745 | 2(Loss) | true |
| Glaze | 1713.81 | 0.351514 | 4721.5ms | 83958 | 1280 | 3.45219e+07 | 46719.7 | 1.01933 | 3(Loss) | true |
| simdjson (ondemand) | 1002.25 | 0.616952 | 8244.41ms | 83958 | 320 | 7.77358e+07 | 79888.5 | 2.37096 | 4(Loss) | true |
