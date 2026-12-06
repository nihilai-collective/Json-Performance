
----
### Github Events Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Github%20Events%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Github%20Events%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2247.42 | 0.595949 | 3386.02ms | 65103 | 1280 | 3.46946e+07 | 27625.9 | 0.386777 | 1(Win) | true |
| Glaze | 2116.16 | 0.136941 | 3872.72ms | 65103 | 80 | 129140 | 29339.5 | 0.18104 | 2(Loss) | true |
| Jsonifier (two-stage) | 1845.67 | 0.387636 | 4062.15ms | 65103 | 2560 | 4.35294e+07 | 33639.4 | 2.44448 | 3(Loss) | true |
| simdjson (ondemand) | 1123.15 | 1.2461 | 6335.37ms | 65103 | 40 | 1.89798e+07 | 55279.2 | 0.874059 | 4(Loss) | true |
