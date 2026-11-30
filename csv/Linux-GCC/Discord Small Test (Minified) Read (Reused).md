
----
### Discord Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2686.94 | 0.347628 | 194.702ms | 4857 | 2560 | 91937 | 1723.89 | 0.0128042 | 0.906193 | 1(Win) | true |
| Glaze | 2135.58 | 0.135918 | 241.874ms | 4857 | 30 | 260.723 | 2168.97 | 0.26349 | 1.14499 | 2(Loss) | true |
| Jsonifier (two-stage) | 2010.54 | 0.170876 | 255.713ms | 4857 | 4890 | 75785 | 2303.85 | 0.122104 | 1.21613 | 3(Loss) | true |
| simdjson (reflection) | 1773.39 | 0.0901869 | 286.394ms | 4857 | 80 | 443.922 | 2611.95 | 0.0383002 | 1.38096 | 4(Loss) | true |
| simdjson (ondemand) | 1546.44 | 0.0483837 | 322.04ms | 4857 | 80 | 168.019 | 2995.26 | 0.0763123 | 1.58605 | 5(Loss) | true |
