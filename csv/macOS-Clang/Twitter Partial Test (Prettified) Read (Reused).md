
----
### Twitter Partial Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Twitter%20Partial%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Twitter%20Partial%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier STATISTICAL TIE | 5794.55 | 0.202603 | 5475.87ms | 631514 | 40 | 1.7737e+06 | 103935 | 0.0793933 | 1(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 5791.41 | 0.317244 | 5464.74ms | 631514 | 40 | 4.35354e+06 | 103992 | 0.0252809 | 1(Tie) | true |
| simdjson (ondemand) | 4942.2 | 0.121803 | 6408.98ms | 631514 | 320 | 7.05006e+06 | 121860 | 0.0763494 | 3(Loss) | true |
| Glaze | 2785.39 | 0.232383 | 5588.82ms | 631514 | 80 | 2.01973e+07 | 216220 | 0.000254371 | 4(Loss) | true |
