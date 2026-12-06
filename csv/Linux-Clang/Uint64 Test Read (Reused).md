
----
### Uint64 Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Uint64%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Uint64%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1746.91 | 0.329886 | 70.0654ms | 1213 | 40 | 190.882 | 662.2 | 0.271084 | 1.35672 | 1(Win) | true |
| Glaze | 909.162 | 0.319943 | 129.968ms | 1213 | 80 | 1325.78 | 1272.39 | 0.274844 | 2.66395 | 2(Loss) | true |
| simdjson (ondemand) | 303.215 | 0.166483 | 415.182ms | 1213 | 4890 | 197273 | 3815.14 | 0.33058 | 8.10603 | 3(Loss) | true |
