FROM docker.io/library/python:3.13-slim
WORKDIR /app
RUN pip install --no-cache-dir waitress==3.0.2 && touch /app/users.json && mkdir /state && chown 10001:10001 /state
COPY knowledge.py outcomes.py coordinator.py notes.py dashboard.py dashboard.html project_mcp.py shared.py ./
USER 10001:10001
CMD ["python", "-B", "shared.py", "--host", "0.0.0.0", "--db", "/state/shared.sqlite", "--users", "/app/users.json"]
